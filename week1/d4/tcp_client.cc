#include <iostream>
#include <string>
#include <string_view>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <cstring>
//domain -> ip
std::string resolve_host(std::string_view host) {
    struct hostent* h = gethostbyname(host.data());
    if (!h || !h->h_addr) return "";
    return inet_ntoa(*reinterpret_cast<in_addr*>(h->h_addr));
}
int main() {
    constexpr const char* host = "example.com";
    constexpr uint16_t port = 80;
    std::string ip = resolve_host(host);
    if (ip.empty()) {
        std::cerr<<"resolve fail\n";
        return 1;
    }
    std::cout<<"connect to "<< ip << ":" <<port<<'\n';

    // SOCK_STREAM 是TCP 
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }
    sockaddr_in serv{};
    serv.sin_family = AF_INET;
    serv.sin_port = htons(port);
    inet_pton(AF_INET, ip.c_str(), &serv.sin_addr);

    if (connect(fd, reinterpret_cast<sockaddr*>(&serv), sizeof(serv)) < 0) {
        perror("connect");
        close(fd);
        return 1;
    }
    std::cout<<"TCP connect ok (3-way handshake done)\n";

    std::string req = "GET / HTTP/1.1\r\nHost: example.com\r\nConnection: close\r\n\r\n";
    send(fd, req.data(),req.size(),0);

    char buf[1024];
    ssize_t n;
    while((n = recv(fd, buf, sizeof(buf), 0)) > 0) {
        std::cout.write(buf, n);
    }
    close(fd);
    return 0;
}
//g++ -std=c++17 tcp_client.cc -o tcp_client
