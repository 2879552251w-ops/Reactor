#include "Socket.h"
/*
class Socket
{
private:
    const int fd_;       //每个socket都有一个fd，通过构造传进来
public:
    Socket(int fd);     //传入一个fd 
    ~Socket();          //关闭fd

    int fd() const;     //返回fd
    void setreuseaddr(bool on);
    void setreuseport(bool on);
    void settcpnodelay(bool on);
    void setkeepactive(bool on);
    void bind(const InetAddress& servaddr);
    void listen(int nn=128);
    void accept(InetAddress& clientaddr);
    
};
*/

//创建非阻塞fd
int createnonblockfd()
{
    // 创建服务端用于监听的listenfd。
    int listenfd = socket(AF_INET,SOCK_STREAM|SOCK_NONBLOCK,IPPROTO_TCP);
    if (listenfd < 0)
    {
        //perror("socket() failed"); exit(-1);
        printf("%s:%s:%d listen socket create error:%d\n",__FILE__,__FUNCTION__,__LINE__,errno);exit(-1);
    }
    return listenfd;
}

Socket::Socket(int fd):fd_(fd){};
Socket::~Socket()
{
    ::close(fd_);
}
int Socket::fd() const
{
    return fd_;
}
std::string Socket::ip() const
{
    return ip_;
}
uint16_t Socket::port() const
{
    return port_;
}
void Socket::setreuseaddr(bool on)
{

    int optval = on ? 1 : 0;  // 将bool转换为int
    setsockopt(fd_,SOL_SOCKET,SO_REUSEADDR,&optval,static_cast<socklen_t>(sizeof optval));    // 必须的。
}
void Socket::setreuseport(bool on)
{
    int optval = on ? 1 : 0;  // 将bool转换为int
    setsockopt(fd_,SOL_SOCKET,SO_REUSEPORT,&optval,static_cast<socklen_t>(sizeof optval));    // 有用，但是，在Reactor中意义不大。
}
void Socket::settcpnodelay(bool on)
{
    int optval = on ? 1 : 0;  // 将bool转换为int
     setsockopt(fd_,SOL_SOCKET,TCP_NODELAY,&optval,static_cast<socklen_t>(sizeof optval));    // 必须的。
}
void Socket::setkeepactive(bool on)
{
    int optval = on ? 1 : 0;  // 将bool转换为int
    setsockopt(fd_,SOL_SOCKET,SO_KEEPALIVE,&optval,static_cast<socklen_t>(sizeof optval));    // 可能有用，但是，建议自己做心跳。
}

void Socket::bind(const InetAddress& servaddr)
{
    if (::bind(fd_,servaddr.addr(),sizeof(sockaddr)) < 0 )
    {
        perror("bind() failed"); close(fd_); exit(-1);
    }

    setipport(servaddr.ip(),servaddr.port());
}
void Socket::listen(int nn)
{
    if (::listen(fd_,nn) != 0 )        // 在高并发的网络服务器中，第二个参数要大一些。
    {
        perror("listen() failed"); close(fd_); exit(-1);
    }
}
int Socket::accept(InetAddress& clientaddr)
{
    sockaddr_in peeraddr;
    socklen_t len = sizeof(peeraddr);
    int clientfd = accept4(fd_,(sockaddr*)&peeraddr,&len,SOCK_NONBLOCK);

    clientaddr.setaddr(peeraddr);             // 客户端的地址和协议。

    return clientfd;
}

void Socket::setipport(const std::string& ip,uint16_t port)
{
    ip_=ip;
    port_=port;
}
