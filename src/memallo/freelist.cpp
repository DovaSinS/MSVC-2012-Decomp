extern "C" __declspec(dllimport) void *__stdcall InterlockedPushEntrySList(void *head, void *entry);
extern char g_103f9978[];                           // MEMALLO::FreedPools
struct pool {
    pool *next;
};
class MEMALLO {
public:
    static void FreePoolList(pool *first, pool *last);
};

// Hands every pool of the list back to the list of freed pools. `last` is not used.
// @ 0x10197360 exact
void MEMALLO::FreePoolList(pool *first, pool *)
{
    while (first) {
        pool *next = first->next;
        InterlockedPushEntrySList(g_103f9978, first);
        first = next;
    }
}
