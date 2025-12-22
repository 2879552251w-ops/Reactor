/*
 * 程序名：tcpepoll.cpp，此程序用于演示采用epoll模型实现网络通讯的服务端。
 * 作者：吴从周
*/
#include "EchoServer.h"
#include "signal.h"
EchoServer* echoServer;

void Stop(int sig)
{
  printf("sig=%d\n",sig);
  printf("echoserver已停止\n");
  echoServer->stop();
  delete echoServer;
  exit(-1);
}
int main(int argc,char *argv[])
{
    if (argc != 3) 
    { 
        printf("usage: ./tcpepoll ip port\n"); 
        printf("example: ./tcpepoll 192.168.150.128 5085\n\n"); 
        return -1; 
    }

    signal(SIGINT,Stop);
    signal(SIGTERM,Stop);

    echoServer=new EchoServer(argv[1],atoi(argv[2]),1,1);
    echoServer->start();
  return 0;
}