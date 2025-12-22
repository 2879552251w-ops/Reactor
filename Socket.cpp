#include "Socket.h"

/*
class Socket
{
private:
    const int fd_;
public:
    Socket(int fd);
    ~Socket();

    int fd() const;
    void setreuseaddr();
    void setreuseport();
    void setnodelay();
    void setalive();
    void bind(const InetAddress& servaddr);
    void listen(int n=128);
    void accept(InetAddress& clientaddr);
};
*/
int createnonblocking()
{
    int fd = socket(AF_INET,SOCK_STREAM|SOCK_NONBLOCK,IPPROTO_TCP);
    if (fd < 0)
    {
        printf("File:%s Function:%s Line:%d erron:%d",__FILE__,__FUNCTION__,__LINE__,errno); exit(-1);
    }
    return fd;
}

Socket::Socket(int fd):fd_(fd){}
Socket::~Socket()
{
    ::close(fd_);
}

int Socket::fd() const{ return fd_;}
void Socket::setreuseaddr()
{
    // 设置listenfd的属性，如果对这些属性不熟悉，百度之。
    int opt = 1; 
    setsockopt(fd_,SOL_SOCKET,SO_REUSEADDR,&opt,static_cast<socklen_t>(sizeof opt));    // 必须的。
}
void Socket::setreuseport()
{
    int opt = 1; 
    setsockopt(fd_,SOL_SOCKET,SO_REUSEPORT ,&opt,static_cast<socklen_t>(sizeof opt));    // 有用，但是，在Reactor中意义不大。
}
void Socket::setnodelay()
{
    int opt = 1; 
    setsockopt(fd_,IPPROTO_TCP,TCP_NODELAY,&opt,static_cast<socklen_t>(sizeof opt));    // 必须的。
}
void Socket::setalive()
{
    int opt = 1; 
    setsockopt(fd_,SOL_SOCKET,SO_KEEPALIVE,&opt,static_cast<socklen_t>(sizeof opt));    // 可能有用，但是，建议自己做心跳。
}
void Socket::bind(const InetAddress& servaddr)
{
    if (::bind(fd_,servaddr.addr(),sizeof(sockaddr)) < 0 )
    {
        perror("bind() failed"); close(fd_); exit(-1);
    }
    ip_=servaddr.ip();
    port_=servaddr.port();
}
void Socket::listen(int n)
{
    if (::listen(fd_,128) != 0 )        // 在高并发的网络服务器中，第二个参数要大一些。
    {
        perror("listen() failed"); close(fd_); exit(-1);
    }
}
int Socket::accept(InetAddress &clientaddr)
{
    struct sockaddr_in peeraddr;
    socklen_t len = sizeof(peeraddr);
    int clientfd = accept4(fd_,(struct sockaddr*)&peeraddr,&len,SOCK_NONBLOCK|SOCK_CLOEXEC);
    clientaddr.setaddr(peeraddr);
    return clientfd;
}

void Socket::setaddr(const InetAddress &clientaddr)
{
    ip_=clientaddr.ip();
    port_=clientaddr.port();
}
std::string Socket::ip(){return ip_;}
uint16_t Socket::port() {return port_;}