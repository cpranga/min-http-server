#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdio>
#include <iostream>
#include <string>
#include <array>
#include <string_view>
#include "request.h"
using namespace std;

int main() {
    const int port = 8080;

    // Create TCP socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;

    // Allow for quick restart on same port
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    // Bind to 0.0.0.0:port
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        return perror("bind"), 1;
    }
    if (listen(sock, 10)) {
        return perror("listen"), 1;
    }
    cout << "Listening on " << port << "\n";

    const string reply =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 12\r\n"
        "Connection: close\r\n"
        "\r\n"
        "Hello World!";

    while (true) {
        sockaddr_in client{};
        socklen_t len = sizeof(client);

        // Block until a client connects
        int conn = accept(sock, (sockaddr*)&client, &len);
        if (conn < 0) {
            perror("accept");
            continue;
        }

        // Read request data, and close connection if nothing is read
        array<char, 4096> buf {};
        ssize_t n = recv(conn, buf.data(), buf.size(), 0);
        if (n <= 0) {
            close(conn);
            continue;
        }

        string req(buf.data(), static_cast<size_t>(n));
        Request request = Request();

        // Process start line (method, target, version)
        size_t start = 0;
        int token_idx = 0;
        for (size_t i = 0; i < req.size(); i++) {
            char c = req[i];
            bool at_end = (i + 1) == req.size();
            bool split = (c == ' ') || (c == '\r') || (c == '\n');

            if (split || at_end) {
                // If we're at the end of the request, read it all
                // else, read up to current
                size_t end = split ? i : i + 1;
                if (end > start) {
                    string_view tok(req.data() + start, end - start);
                    if (token_idx == 0) request.setMethod(string(tok));
                    else if (token_idx == 1) request.setPath(string(tok));
                    else if (token_idx == 2) {
                        request.setHttpVersion(string(tok));
                        break;
                    }
                }
                if (c == '\r' || c == '\n') break;
                start = i + 1;
            }
        }

        // Start reading headers, which start after first line
        size_t headers_start = req.find("\r\n");
        if (headers_start == string::npos) {
            close(conn);
            continue;
        }
        headers_start += 2; // Skip the CRLF

        // An entirely blank line seperates the headers block from the body block
        size_t headers_end = req.find("\r\n\r\n", headers_start);
        if (headers_end == string::npos) {close(conn); continue;}

        unordered_map<string, string> headers;
        size_t line_pos = headers_start;
        while (line_pos < headers_end) {
            size_t line_end = req.find("\r\n", line_pos);
            if (line_end == string::npos || line_end > headers_end) break;
            size_t colon = req.find(':', line_pos);
            if (colon != string::npos && colon < line_end) {
                string key = req.substr(line_pos, colon - line_pos);
                size_t value_start = colon + 1;

                // Handle multiple spaces after colon
                while (value_start < line_end && req[value_start] == ' ') value_start++;
                string value = req.substr(value_start, line_end - value_start);
                headers.emplace(move(key), move(value));
            }
            line_pos = line_end + 2; // Move past CRLF
        }
        request.setHeaders(headers);

        // Finish up by reading Body, using Content-Length to know when to stop
        string body = "";
        auto it = headers.find("Content-Length");
        if (it != headers.end()) {
            size_t content_length = static_cast<size_t>(stoi(it->second));
            size_t body_start = headers_end + 4;
            if (body_start + content_length <= req.size()) {
                body = req.substr(body_start, content_length);
            }
        }
        request.setBody(body);

        // Build and send a simple response (send loop handles short writes)
        size_t sent = 0;
        while (sent < reply.size()) {
            ssize_t wrote = send(conn, reply.data() + sent, reply.size() - sent, 0);
            if (wrote <= 0) break;
            sent += static_cast<size_t>(wrote);
        }

        close(conn);
    }
    close(sock);
}
