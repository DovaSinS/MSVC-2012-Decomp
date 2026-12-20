// build: ltcg /Ob1 /EHs-c-
#include "worker_lifetime.h"

// @ 0x100f2770 exact
// @ 0x100f27c0 forced inline ??_GThread@ThreadPool@@QAEPAXI@Z no
template void HeapDelete<ThreadPool::Thread>(ThreadPool::Thread *);
