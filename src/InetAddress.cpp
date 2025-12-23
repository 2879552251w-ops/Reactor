#include "InetAddress.h"

/*
//socket的地址协议类
class InetAddress
{
private:
    sockaddr_in addr_;    //表示协议的结构体
public:
    InetAddress(const std::string &ip,uint16_t port);  //监听的fd用这个
    InetAddress(struct sockaddr_in addr):addr_(addr){}  //客户端连上的fd用这个
    ~InetAddress();

    const char* ip() const;             //返回字符串表示的ip，例如：192.168.181.135
    uint16_t port() const;              //返回整数表示的端口号，例如：5005 80 22
    const sockaddr *addr() const;       //返回addr_的成员地址，直接转换为sockaddr
}
*/
InetAddress::InetAddress()
{

}

InetAddress::InetAddress(const std::string &ip,uint16_t port)
{
    addr_.sin_family=AF_INET;
    addr_.sin_addr.s_addr=inet_addr(ip.c_str());
    addr_.sin_port=htons(port);
}

InetAddress::InetAddress(struct sockaddr_in addr):addr_(addr)
{

}

InetAddress::~InetAddress()
{

}

const char* InetAddress::ip() const            //返回字符串表示的ip，例如：192.168.181.135
{
    return inet_ntoa(addr_.sin_addr);
}
uint16_t InetAddress::port() const              //返回整数表示的端口号，例如：5005 80 22
{
    return ntohs(addr_.sin_port);
}
const sockaddr *InetAddress::addr() const       //返回addr_的成员地址，直接转换为sockaddr
{
    return (sockaddr*)&addr_;
}
void InetAddress::setaddr(sockaddr_in clientaddr)
{
    addr_=clientaddr;
}