#pragma once
#include <string>
#include <iostream>

class Buffer
{
private:
    std::string buf_;
public:
    Buffer();
    ~Buffer();

    void append(const char *data,size_t size);
    void appendwithhead(std::string& message);
    size_t size();
    const char* data();
    void clear();
    void erase(int pos,int len);
    bool peekmessage(std::string& message);
};