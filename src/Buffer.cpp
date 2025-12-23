#include "Buffer.h"

/*
class Buffer
{
private:
    std::string buf_;
public:
    Buffer();
    ~Buffer();

    void append(const char* data,size_t size);  //把数据追加到buf_中
    size_t size();          //返回buf大小
    const char* data();     //返回buf地址
    void clear();           //清空buf
*/

Buffer::Buffer(uint16_t sep):sep_(sep)
{

}
Buffer::~Buffer()
{

}

void Buffer::append(const char* data,size_t size)  //把数据追加到buf_中
{
    buf_.append(data,size);
}

void Buffer::appendwithsep(const char* data,uint16_t len)
{
    if(sep_==0)
    {
        buf_.append(data,len);
    }
    else if(sep_==1)
    {
        buf_.append((char*)&len,2);
        buf_.append(data,len);
    }
    else
    {
        const std::string pos="\r\n\r\n";
        buf_.append(data,len);
        buf_.append(pos.data(),pos.size());
    }
}

size_t Buffer::size()           //返回buf大小
{
    return buf_.size();
}

const char* Buffer::data()      //返回buf地址
{   
    return buf_.data();
}

void Buffer::clear()            //清空buf
{
    buf_.clear();
}

void Buffer::erase(size_t pos,size_t nn) //删除从pos开始的nn个字节
{
    buf_.erase(pos,nn);
}

bool Buffer::pickmessage(std::string &ss)      //从buf_中拆分一个报文，放在ss中，如果buf_没有报文，返回false；
{
    if(buf_.empty()) return false;
    if(sep_==0)
    {
        ss=buf_;
        buf_.clear();
    }
    else if(sep_==1)
    {
        uint16_t len;
        memcpy(&len,buf_.data(),2);  //取长度
        if(buf_.size()<len+2) return false;    //判断接收缓冲区满不满一个完整的报文

        ss=buf_.substr(2,len);  //满取出一个报文
        buf_.erase(0,len+2);
    }
    else
    {
      const std::string delimiter = "\r\n\r\n";
        size_t pos = buf_.find(delimiter);
        if (pos == std::string::npos) 
        {
            // 未找到完整分隔符，等待更多数据
            return false;
        }

        // 提取完整报文（不含分隔符）
        ss.assign(buf_.data(), pos);
        // 删除报文及分隔符
        buf_.erase(0, pos + delimiter.size());
    }
    return true;
}
/*
int main()
{
    std::string s1="aaaaaaaaaaaaa";
    Buffer buf;
    buf.appendwithsep(s1.data(),s1.size());
    std::string s2;
    buf.pickmessage(s2);
    std::cout<<s2<<std::endl;
}*/