// build: /EHs-c-
#include "workers.h"
#include <new>
#include <stdlib.h>

class rwlock {};

template<class T>
void HeapDelete(T *p)
{
    if (p) {
        p->~T();
        free(p);
    }
}

// @ 0x100fb5d0 exact
template void HeapDelete<rwlock>(rwlock *);

template<class T>
T *HeapAllocate()
{
    void *p = p2malloc(sizeof(T));
    return p ? new (p) T() : 0;
}

// @ 0x100f23a0 open frame: the original reserves a stack word and calls the constructor; the build tail-jumps
template ThreadPool *HeapAllocate<ThreadPool>();

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct MEMALLO {
    typedef std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> > Allocators;
    static AccessControlled<Allocators *, ValidateNoWorkerWrite> allocators;
    static void ReserveMemoryAllocatorSlots(unsigned long);
};

// @ 0x100f29c0 open frame: the original reserves an extra stack word around resize
void MEMALLO::ReserveMemoryAllocatorSlots(unsigned long workers)
{
    allocators.value->resize(workers + 1);
}

struct tagFUNC {
    char field_0[0xe4];
    unsigned field_e4 : 29;
    unsigned skipCodegen : 1;
    unsigned codegenResult : 1;
};
int dop2_Codegen(tagFUNC *);

// @ 0x10095cf0 exact
void ProcessFunction(tagFUNC *func)
{
    if (!func->skipCodegen)
        func->codegenResult = dop2_Codegen(func);
}
