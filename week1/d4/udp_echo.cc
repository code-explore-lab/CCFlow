#include <string_view>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <thread>
#include <iostream>
#include <cstdio>
#include <cstring>
#include <chrono>
constexpr uint16_t PORT = 9000;
constexpr const char* LOCAL_IP = "127.0.0.1";
// receiver thread
void receiver() {
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket recv");
        return ;
    }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    inet_pton(AF_INET, LOCAL_IP,&addr.sin_addr);
    if (bind(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        perror("bind");
        close(fd);
        return ;
    }
    std::cout<<"[recv] bind on 127.0.0.1: " << PORT<<'\n';
    char buf[256];
    sockaddr_in peer{};
    socklen_t peer_len = sizeof(peer);
    while (true) {
        ssize_t n = recvfrom(fd, buf, sizeof(buf), 0, 
    reinterpret_cast<sockaddr*>(&peer), &peer_len);
        if (n <= 0) break;
        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &peer.sin_addr, ip, sizeof(ip));
        std::cout<<"[recv] from "<<ip <<":"<<ntohs(peer.sin_port)<<" len = " << n << " data: "<<std::string(buf, n)<<'\n';
    }
    close(fd);
} 
//send thread
void sender() {
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket send");
        return ;
    }
    sockaddr_in dst{};
    dst.sin_family = AF_INET;
    dst.sin_port = htons(PORT);
    inet_pton(AF_INET, LOCAL_IP, &dst.sin_addr);
    for(int i = 0; i < 5; i++) {
        std::string msg = "udp packet "  + std::to_string(i);
        ssize_t n = sendto(fd, msg.data(), msg.size(), 0, 
    reinterpret_cast<sockaddr*>(&dst), sizeof(dst));
    if (n < 0) {
        perror("sendto");
    } else {
        std::cout<<"[send] "<<msg<<'\n';
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
    close(fd);
}
int main() {
    std::thread t_recv(receiver);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    sender();
    t_recv.join();
    return 0;
}
// g++ -std=c++17 udp_echo.cc -o udp_echo -pthread
