#include "Buffer.h"
#include "cstring"
/*
class Buffer
{
private:
    std::string buf_;
public:
    Buffer();
    ~Buffer();

    void apprnd(const char *data,size_t size);
    size_t size();
    const char* data();
    void clear();
};
*/

Buffer::Buffer(){
}

Buffer::~Buffer(){}

void Buffer::append(const char *data,size_t size)
{
    buf_.append(data,size);
}
void Buffer::appendwithhead(std::string& message)
{
    int len =message.size();
    std::string s((char*)&len,4);
    message=s+message;
}
size_t Buffer::size()
{
    return buf_.size();
}
const char* Buffer::data()
{
    return buf_.c_str();
}
void Buffer::clear()
{
    buf_.clear();
}
void Buffer::erase(int pos,int len)
{
    buf_.erase(pos,len);
}
bool Buffer::peekmessage(std::string& message)
{
    int len;
    memcpy(&len,data(),4);
    if(size()<len+4) return false;
    message=std::string(data()+4,len);
    erase(0,len+4);
    return true;
}
