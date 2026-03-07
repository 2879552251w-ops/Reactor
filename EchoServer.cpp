#include "EchoServer.h"
/*
class EchoServer
{
private:
    TcpServer tcpserver_;
public:
    EchoServer(const std::string& ip,const uint16_t port);
    ~EchoServer();
    void start();
};
*/

EchoServer::EchoServer(const std::string& ip,
                            const uint16_t port,
                            int subthreadnum,int wkthreadnum)
        :tcpserver_(ip,port,subthreadnum),wktp_(wkthreadnum,"WORK")
{
    tcpserver_.setcloseconnectioncb([](spConnection conn)
    {
        printf("client(fd=%d) closed.\n",conn->fd());
    });
    tcpserver_.seterrorconnectioncb([](spConnection conn)
    {
        int err;
        socklen_t len=sizeof(err);
        getsockopt(conn->fd(), SOL_SOCKET, SO_ERROR,&err,&len);
        printf("client(fd=%d) error(%d) : %s.\n",conn->fd(),err,strerror_tl(err));
    });
    tcpserver_.setonmessagecb([this](spConnection conn,std::string&& message)
    {
        printf("recv(fd=%d):%s\n",conn->fd(),message.data());
        if(wktp_.threadsize()==0)
        {
            std::string s="reply:"+message;
            conn->send(std::move(s));
        }
        else
        {
            wktp_.addtask([conn,message]() mutable {  //业务；逻辑添加到线程池中
                message="reply:"+message;
                conn->send(std::move(message));
            });
        }
            
    });
}
EchoServer::~EchoServer(){}

void EchoServer::start()
{
    tcpserver_.start();
}

void EchoServer::stop()
{
    wktp_.stop();
    tcpserver_.stop();
}
