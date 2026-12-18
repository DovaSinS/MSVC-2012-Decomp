extern "C" __declspec(dllimport) void *__stdcall InterlockedPopEntrySList(void *head);
extern char g_103f9978[];
struct pool {
    pool *next;
    unsigned size;
};
void *p2malloc(unsigned size);
class MEMALLO {
public:
    static pool *GetPool();
};

// A pool of 4 KB, a freed one when there is one.
// @ 0x10109380 forced 0,2,1
pool *MEMALLO::GetPool()
{
    pool *p = (pool *)InterlockedPopEntrySList(g_103f9978);
    if (!p) {
        p = (pool *)p2malloc(0x1000);
        p->size = 0x1000 - sizeof(pool);
    }
    return p;
}
