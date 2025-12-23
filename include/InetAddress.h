#pragma once

#include <string>
#include <cstdlib>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstring>

//socket的地址协议类
class InetAddress
{
private:
    sockaddr_in addr_;    //表示协议的结构体
public:
    InetAddress();
    InetAddress(const std::string &ip,uint16_t port);  //监听的fd用这个
    InetAddress(struct sockaddr_in addr);  //客户端连上的fd用这个
    ~InetAddress();

    const char* ip() const;             //返回字符串表示的ip，例如：192.168.181.135
    uint16_t port() const;              //返回整数表示的端口号，例如：5005 80 22
    const sockaddr *addr() const;       //返回addr_的成员地址，直接转换为sockaddr
    void setaddr(sockaddr_in clientaddr); //设置addr成员的值
};