// build: /GS
#include <excpt.h>
#include <algorithm>

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, NoMTDependencies, P2IsCOM;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> WorkerThreadCount;
extern volatile long AbortInProgress;
extern const unsigned short g_100287c0[];
struct _EXCEPTION_POINTERS;
int ExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
__declspec(noreturn) void assert(const unsigned short *, int);
void CoffCleanupTmpFile();
void CoffDeleteSections();
void __cdecl ExitCleanup(int);
void FreeContext();
void destroy_locks();
bool CompileTargetsClr();

// @ 0x100f9a50 open 72% other: SEH filter at 0x102a9212 lacks a public counterpart; ExitCleanup takes zero in ecx in the linked original
void MainFinal()
{
    if (AbortInProgress)
        return;
    __try {
        if (P2IsCOM.value) {
            CoffCleanupTmpFile();
            CoffDeleteSections();
        }
    } __except (ExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        assert(g_100287c0, 0x299);
    }
    ExitCleanup(0);
    FreeContext();
    destroy_locks();
}

// @ 0x100f2d20 forced 0,1,4,5,6,8,9,2,3,7
void FinalizeWorkerThreadCount()
{
    if (PogoMasterFlag.value == 1)
        WorkerThreadCount.value = 1;
    else if (CompileTargetsClr()) {
        NoMTDependencies.value = 1;
        WorkerThreadCount.value = 1;
    } else {
        unsigned long count = WorkerThreadCount.value;
        WorkerThreadCount.value = std::min(std::max(count, 1ul), 64ul);
    }
}
