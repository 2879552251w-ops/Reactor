#include <sys/syscall.h>
#include <unistd.h>
namespace current_thread
{
    thread_local static int threadid=0;
    inline int getcurid()
    {
        if(__builtin_expect(threadid==0,0))
        {
            threadid=::syscall(SYS_gettid);
        }
        return threadid;
    }
};