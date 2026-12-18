// build: ltcg /Ob1
#include "workers.h"
#include <stdlib.h>

extern "C" {
__declspec(dllimport) unsigned long __stdcall GetTickCount();
__declspec(dllimport) unsigned long __stdcall WaitForMultipleObjectsEx(
    unsigned long, void *const *, int, unsigned long, int);
}

// All observed callers wait for every handle indefinitely. An APC completion
// wakes the thread but does not mean the workers have finished.
// @ 0x100f2a00 exact
unsigned long AlertableWaitForMultipleObjects(unsigned long count, void *const *handles,
                                             int waitAll, unsigned long timeout)
{
    GetTickCount();
    unsigned long result;
    do {
        result = WaitForMultipleObjectsEx(count, handles, waitAll, timeout, 1);
    } while (result == 0xc0);
    return result;
}

// @ 0x100f2a90 exact
void ThreadPool::WaitForWorkers(unsigned long)
{
    void **events = (void **)p2malloc(count * sizeof(void *));
    for (unsigned i = 0; i < count; ++i)
        events[i] = threads.first[i]->finished;
    if (AlertableWaitForMultipleObjects(count, events, 1, ~0ul))
        HardTerminate();
    free(events);
}
