// mtdependency.obj: dependency-edge bookkeeping.

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0xba];
    long refcount;                                     // +0xba
};
#pragma pack(pop)

struct EdgeNode {
    EdgeNode *next;                                    // 0
    tagSYMBOL *sym;                                    // 4
};

extern __declspec(thread) char tls_3b8[];

long __declspec(dllimport) InterlockedDecrement(long *);

#pragma pack(push, 1)
class MTDependencyGraph {
    char pad_0[0xbe];
    EdgeNode *head;                                    // +0xbe

    int RemoveEdge(tagSYMBOL *a, tagSYMBOL *b);
};
#pragma pack(pop)

// @ 0x101d7a10 open regalloc: the original keeps the graph in ecx and the symbol in ebx/edx, walking the edge list from [ecx+0xbe]; the build uses eax/edx/edi and reverses the load order.
int MTDependencyGraph::RemoveEdge(tagSYMBOL *a, tagSYMBOL *b)
{
    MTDependencyGraph *self = (MTDependencyGraph *)a;
    EdgeNode *node = self->head;
    EdgeNode *prev = 0;
    while (node) {
        EdgeNode *next = node->next;
        if (node->sym == b) {
            if (prev)
                prev->next = next;
            else
                self->head = next;
            EdgeNode **free = (EdgeNode **)tls_3b8;
            node->next = *free;
            *free = node;
            InterlockedDecrement(&b->refcount);
        } else {
            prev = node;
        }
        node = next;
    }
    return b->refcount;
}
