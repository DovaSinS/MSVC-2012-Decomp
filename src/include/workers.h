// Worker pool as used by main.obj and threadpool.obj.
#pragma once

template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T, class Alloc> class vector {
public:
    T *first, *last, *limit;
    vector() : first(0), last(0), limit(0) {}
    void resize(unsigned);
    void push_back(T &&);
};
}

class ThreadPool {
public:
    struct Thread {
        void *handle;
        void *finished;
        void *ready;
        ThreadPool *owner;
        void (__fastcall *work)(Thread *);
        int index;

        Thread(ThreadPool *, int);
        static unsigned __stdcall ThreadMain(void *);
        static void Close(Thread *);
        unsigned Main();
    };

    ThreadPool();
    void WaitForWorkers(unsigned long);
private:
    long exceptionThread;
    std::vector<Thread *, UTCPoolAllocator<48, Thread *> > threads;
    unsigned count;
    void SetThreadCount(unsigned);
    friend void DestroyThreadPool();
    void CloseThreads(unsigned long);
};

void *p2malloc(unsigned);
__declspec(noreturn) void HardTerminate();
