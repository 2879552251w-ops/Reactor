#include "Acceptor.h"

#include "Connection.h"

Acceptor::Acceptor(EventLoop*loop,const std::string& ip,int port):loop_(loop),servsock_(createnonblocking()),acceptchannel_(loop_,servsock_.fd())
{
    InetAddress servaddr(ip,port);
    servsock_.setalive();
    servsock_.setreuseaddr();
    servsock_.setreuseport();
    servsock_.setnodelay();
    servsock_.bind(servaddr);
    servsock_.listen();

    acceptchannel_.setreadcallback([this]
    {
        InetAddress clientaddr;
        std::unique_ptr<Socket> clientsock(new Socket(servsock_.accept(clientaddr)));
        clientsock->setaddr(clientaddr);
        //printf ("New Connection(fd=%d,ip=%s,port=%d) ok.\n",clientsock->fd(),clientsock->ip(),clientsock->port());
        if(newconnection_) newconnection_(std::move(clientsock));
    });
    acceptchannel_.enablereading();
}

Acceptor::~Acceptor()
{
}

void Acceptor::setnewconnection(std::function<void(std::unique_ptr<Socket>)>fn)
{
    newconnection_=fn;
}