#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xba];
    long pendingEdges;
};
#pragma pack(pop)
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long *n);
template <class T> class WorkQueueBase {
public:
    void Enqueue(T item);
};
extern WorkQueueBase<tagSYMBOL *> *g_103f9840;
class MTDependencyGraph {
    int MarkEdgeCompleted(tagSYMBOL *from, tagSYMBOL *to);
};

// One dependency less for a function. With the last one gone it goes to the work queue.
// @ 0x100f1940 exact
int MTDependencyGraph::MarkEdgeCompleted(tagSYMBOL *, tagSYMBOL *to)
{
    long left = InterlockedDecrement(&to->pendingEdges);
    if (left == 0)
        g_103f9840->Enqueue(to);
    return left;
}
