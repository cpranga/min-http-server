#include <cstdlib>
#include <string>
#include <unordered_map>

using namespace std;

class Request {
public:
    Request() {};
    Request(string method, string path, string http_version, unordered_map<string, string> headers, string body): method(method), path(path), http_version(http_version), headers(headers), body(body) {};

    void setMethod(string method) {this->method = method;}
    void setPath(string path) {this->path = path;}
    void setHttpVersion(string http_version) {this->http_version = http_version;}
    void setHeaders(unordered_map<string, string> headers) {this->headers = move(headers);}
    void setBody(string body) {this->body = body;}

private:
    string method;
    string path;
    string http_version;
    unordered_map<string, string> headers;
    string body;
};