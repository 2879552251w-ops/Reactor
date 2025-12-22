#include "TcpServer.h"
/*
class TcpServer
{
private:
    EventLoop mainloop_;
public:
    TcpServer(const std::string& ip,uint16_t port);
    ~TcpServer();
    
};
*/

const char* strerror_tl(int err)
{
    thread_local char buf[1024];
    buf[0] = '\0';
    strerror_r(err, buf, sizeof(buf));
    return buf;
}

TcpServer::TcpServer(const std::string& ip,uint16_t port,int threadnum)
            :threadnum_(threadnum),tp_(threadnum,"IO"),acceptor_(&mainloop_,ip,port),mainloop_(true)
{
    mainloop_.setepolltimeoutcallback([this](EventLoop* ev)
    {
        if(epolltimeoutcb_)epolltimeoutcb_(ev);
    });
    acceptor_.setnewconnection([this](std::unique_ptr<Socket> clientsock)
    {
        spConnection conn(new Connection(subloops_[clientsock->fd()%threadnum_].get(),std::move(clientsock)));
        conns_[conn->fd()]=conn;
        subloops_[conn->fd()%threadnum_]->addconn(conn);
        conn->setclosecallback([this](spConnection conn)
        {
            if(closeconnectioncb_)closeconnectioncb_(conn);
            mainloop_.runinloop([this,conn]{this->conns_.erase(conn->fd());});
        });
        conn->seterrorcallback([this](spConnection conn)
        {
            errorconnectioncb_(conn);
            mainloop_.runinloop([this,conn]{this->conns_.erase(conn->fd());});
        });
        conn->setonmessagecallback([this](spConnection conn,std::string&& message)
        {
            if(onmessagecb_)onmessagecb_(conn,std::move(message));
        });
        conn->setwritecompletecallback([this](spConnection conn)
        {
            if(sendcompletecb_)sendcompletecb_(conn);
        });
        printf ("New Connection(fd=%d,ip=%s,port=%d) ok.\n",conn->fd(),conn->ip().c_str(),conn->port());
    });

    for(int ii=0;ii<threadnum_;ii++)
    {
        subloops_.emplace_back(new EventLoop(false));
        //subloops_[ii]->setepolltimeoutcallback([](EventLoop*){printf("Epoll timeoutput\n");});
        tp_.addtask(std::bind(&EventLoop::loop,subloops_[ii].get()));
    }
}

TcpServer::~TcpServer()
{
}

void TcpServer::start()
{
    mainloop_.loop();
}
void TcpServer::stop()
{
    mainloop_.stop();
    printf("主事件循环已停止。\n");
    for(int ii=0;ii<threadnum_;ii++)
    {
        subloops_[ii]->stop();
    }
    printf("从事件循环已停止。\n");
    tp_.stop();
    printf("IO线程池已停止。\n");
}
void TcpServer::seterrorconnectioncb(std::function<void(spConnection)>fn)
{
    errorconnectioncb_=fn;
}
void TcpServer::setsendcompletecb(std::function<void(spConnection)>fn)
{
    sendcompletecb_=fn;
}
void TcpServer::setcloseconnectioncb(std::function<void(spConnection)>fn)
{
    closeconnectioncb_=fn;
}
void TcpServer::setonmessagecb(std::function<void(spConnection,std::string&&)>fn)
{
    onmessagecb_=fn;
}
void TcpServer::setepolltimeoutcb(std::function<void(EventLoop*)>fn)
{
    epolltimeoutcb_=fn;
}