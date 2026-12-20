#pragma once
#include <stdlib.h>

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T, class Alloc> class vector {
protected:
    void _Tidy();
public:
    T *first, *last, *limit;
    ~vector() { _Tidy(); }
};
template<class T> struct _Simple_types {};
template<class Types> class _Vector_val {};
template<class Vector> class _Vector_const_iterator {
public:
    void *position;
    bool operator!=(const _Vector_const_iterator &) const;
};
}

struct _EXCEPTION_POINTERS;
class ThreadPool {
public:
    struct Thread {
        void *handle, *finished, *ready;
        ThreadPool *owner;
        void (__fastcall *work)(Thread *);
        unsigned index;
        unsigned Main();
        ~Thread() { CloseHandle(handle); }
        static void operator delete(void *) {}
    };
    void CreateWorkers(void (__fastcall *)(Thread *), unsigned);
    static void operator delete(void *) {}
private:
    long exceptionThread;
    std::vector<Thread *, UTCPoolAllocator<48, Thread *> > threads;
    unsigned count;
    void SetThreadCount(unsigned);
    int ExceptionFilter(const Thread &, _EXCEPTION_POINTERS *);
};

// The scalar deleting destructor tears down the object; HeapDelete frees its storage.
template<class T> void HeapDelete(T *p)
{
    if (p) {
        delete p;
        free(p);
    }
}
