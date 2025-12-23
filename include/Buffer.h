#pragma once
#include <string>
#include <iostream>
#include <cstring>

class Buffer
{
private:
    std::string buf_;
    const uint16_t sep_; //报文分隔符:0-无分隔符（固定长度，视频会议），1-二字节长度的报头，2-"\r\n\r\n"分隔符(http协议)
public:
    Buffer(uint16_t sep_=1);
    ~Buffer();

    void append(const char* data,size_t size);  //把数据追加到buf_中
    void appendwithsep(const char*data,uint16_t len); //把数据长度+数据内容，的格式添加到buf后
    size_t size();          //返回buf大小
    const char* data();     //返回buf地址
    void clear();           //清空buf
    void erase(size_t pos,size_t nn); //删除从pos开始的nn个字节
    bool pickmessage(std::string &ss);      //从buf_中拆分一个报文，放在ss中，如果buf_没有报文，返回false；
};
