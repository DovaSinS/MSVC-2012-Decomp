// build: /EHs-c-
#include "workers.h"
#include <new>
#include <stdlib.h>

extern "C" {
__declspec(dllimport) void *__stdcall CreateEventW(void *, int, int, const wchar_t *);
__declspec(dllimport) unsigned __cdecl _beginthreadex(void *, unsigned, unsigned (__stdcall *)(void *),
                                                     void *, unsigned, unsigned *);
__declspec(dllimport) void __cdecl _endthreadex(unsigned);
}

// @ 0x100f23c0 exact
ThreadPool::ThreadPool() : count(0)
{
    exceptionThread = 0;
    SetThreadCount(1);
}

// @ 0x100f2580 exact
ThreadPool::Thread::Thread(ThreadPool *pool, int number) : owner(pool), index(number)
{
    finished = CreateEventW(0, 0, 0, 0);
    if (!finished)
        HardTerminate();
    ready = CreateEventW(0, 0, 0, 0);
    if (!ready)
        HardTerminate();
    handle = (void *)_beginthreadex(0, 0, ThreadMain, this, 0, 0);
    if (!handle)
        HardTerminate();
}

// @ 0x101aa6f0 exact
unsigned __stdcall ThreadPool::Thread::ThreadMain(void *context)
{
    return static_cast<Thread *>(context)->Main();
}

// @ 0x101aa740 exact
void ThreadPool::Thread::Close(Thread *)
{
    _endthreadex(0);
}

template<class T, class A, class B>
T *HeapAllocate(A &&a, B &&b)
{
    void *p = p2malloc(sizeof(T));
    return p ? new (p) T(a, b) : 0;
}

// @ 0x100f2790 forced 0,1,3,2
template ThreadPool::Thread *HeapAllocate<ThreadPool::Thread, ThreadPool *const, unsigned &>(
    ThreadPool *const &&, unsigned &);

// @ 0x100f2960 open frame: the build uses a 12-byte frame and a separate temporary for push_back; the original reserves 16 bytes and reuses the argument slot
void ThreadPool::SetThreadCount(unsigned requested)
{
    if (requested <= count)
        return;
    for (unsigned i = count; i < requested; ++i)
        threads.push_back(HeapAllocate<Thread>(this, i));
    count = requested;
}
