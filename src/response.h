using namespace std;
#include <cstdlib>
#include <string>
#include <unordered_map>

class Response {
public:
    Response(string http_version, int status_code, unordered_map<string, string> headers, string data) : http_version(http_version), status_code(status_code), headers(headers), data(data) {};
private:
    string http_version;
    int status_code;
    unordered_map<string, string> headers;
    string data;
};
