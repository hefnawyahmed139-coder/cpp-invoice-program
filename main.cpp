// Invoice App - C++ (simple local web interface)
// The C++ program is a tiny web server on localhost.
// It does the invoice math; the browser shows the page.
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
using namespace std;

struct Item {
    string name;
    int qty;
    double price;
};

// read a whole file into a string
string readFile(const string &path) {
    ifstream f(path.c_str(), ios::binary);
    if (!f) return "";
    stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

// body format:
// line 1: discount_percent tax_percent
// next lines: qty|price|name
string calculate(const string &body) {
    istringstream in(body);
    double discountPercent = 0, taxPercent = 0;
    in >> discountPercent >> taxPercent;
    string line;
    getline(in, line); // finish first line

    vector<Item> items;
    while (getline(in, line)) {
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        if (p1 == string::npos || p2 == string::npos) continue;
        Item it;
        it.qty = atoi(line.substr(0, p1).c_str());
        it.price = atof(line.substr(p1 + 1, p2 - p1 - 1).c_str());
        it.name = line.substr(p2 + 1);
        if (it.qty < 0 || it.price < 0) continue;
        items.push_back(it);
    }

    double subtotal = 0;
    ostringstream lineTotals;
    lineTotals << fixed << setprecision(2);
    for (size_t i = 0; i < items.size(); i++) {
        double t = items[i].qty * items[i].price;
        subtotal += t;
        lineTotals << t << "\n";
    }
    double discount = subtotal * discountPercent / 100.0;
    double afterDiscount = subtotal - discount;
    double tax = afterDiscount * taxPercent / 100.0;
    double total = afterDiscount + tax;

    ostringstream out;
    out << fixed << setprecision(2);
    out << subtotal << "\n" << discount << "\n" << tax << "\n" << total << "\n";
    out << lineTotals.str();
    return out.str();
}

string contentType(const string &path) {
    if (path.find(".css") != string::npos) return "text/css; charset=utf-8";
    if (path.find(".js") != string::npos) return "application/javascript; charset=utf-8";
    return "text/html; charset=utf-8";
}

void sendResponse(int client, const string &status, const string &type, const string &body) {
    ostringstream r;
    r << "HTTP/1.1 " << status << "\r\n"
      << "Content-Type: " << type << "\r\n"
      << "Content-Length: " << body.size() << "\r\n"
      << "Connection: close\r\n\r\n" << body;
    string s = r.str();
    send(client, s.c_str(), s.size(), 0);
}

void handleClient(int client) {
    string request;
    char buf[4096];
    size_t headerEnd = string::npos;
    // read until we have the headers
    while (headerEnd == string::npos) {
        int n = recv(client, buf, sizeof(buf), 0);
        if (n <= 0) return;
        request.append(buf, n);
        headerEnd = request.find("\r\n\r\n");
    }
    // find Content-Length (for POST)
    size_t contentLength = 0;
    size_t cl = request.find("Content-Length:");
    if (cl != string::npos) contentLength = atoi(request.c_str() + cl + 15);
    while (request.size() < headerEnd + 4 + contentLength) {
        int n = recv(client, buf, sizeof(buf), 0);
        if (n <= 0) break;
        request.append(buf, n);
    }

    istringstream first(request);
    string method, path;
    first >> method >> path;
    string body = request.substr(headerEnd + 4);

    if (method == "POST" && path == "/calc") {
        sendResponse(client, "200 OK", "text/plain; charset=utf-8", calculate(body));
    } else if (method == "GET") {
        if (path == "/") path = "/index.html";
        // only allow our 3 files
        if (path != "/index.html" && path != "/style.css" && path != "/app.js") {
            sendResponse(client, "404 Not Found", "text/plain", "Not found");
        } else {
            string content = readFile("public" + path);
            if (content.empty()) sendResponse(client, "404 Not Found", "text/plain", "File missing");
            else sendResponse(client, "200 OK", contentType(path), content);
        }
    } else {
        sendResponse(client, "405 Method Not Allowed", "text/plain", "No");
    }
}

int main(int argc, char *argv[]) {
    int port = 8080;
    if (argc > 1) port = atoi(argv[1]);

    int server = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // this computer only
    addr.sin_port = htons(port);

    if (bind(server, (sockaddr *)&addr, sizeof(addr)) < 0) {
        cout << "Cannot use port " << port << ". Try another: ./invoice 9000\n";
        return 1;
    }
    listen(server, 10);
    cout << "Invoice app is running.\n";
    cout << "Open this in your browser: http://localhost:" << port << "\n";
    cout << "Press Ctrl+C to stop.\n";

    while (true) {
        int client = accept(server, NULL, NULL);
        if (client < 0) continue;
        handleClient(client);
        close(client);
    }
    return 0;
}
