class CallGraph;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, Ltcg;
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

namespace InterProceduralCrossPointer {
// @ 0x101354e0 exact
bool IsEnabled()
{
    if (!PogoMasterFlag.value && CGnodes.value && CallGraphInstance.value)
        return bool(Ltcg.value);
    return false;
}
}
