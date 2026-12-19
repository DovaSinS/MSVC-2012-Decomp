// build: ltcg /Ob1 /EHs-c-
#include "symtab.h"

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
// Keep the lock load at each call site rather than specializing the constructor.
extern rwlock *global_symtab_lock;
class AutoWriteLock {
    rwlock *lock;
    bool locked;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (locked) lock->Release(); }
};

// Keep the constructor visible for LTCG to drop its diagnostic arguments.
AutoWriteLock::AutoWriteLock(rwlock *l, char *, int) : lock(l), locked(true)
{
    lock->AcquireExclusive();
}

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
extern tagSYMLIST *g_103e821c;
extern __declspec(thread) tagSYMLIST *tls_3b8;
tagSYMLIST *SsrRemoveFromSymList(tagSYMBOL *, tagSYMLIST **);
tagSYMBOL *SsrFindInitializerSeg(tagSYMBOL *);
char *getmem(unsigned, unsigned);

// @ 0x100f3370 open 89% other: layout 0,1,2,3,5,4 and speed off leave only the linked TLS offset (0x70 instead of 0x3b8)
int SsrRemoveFromGAllocSymList(tagSYMBOL *sym, tagSYMLIST **list)
{
    tagSYMLIST *removed;
    {
        rwlock *volatile &lock = global_symtab_lock;
        AutoWriteLock guard(lock, 0, 0);
        removed = SsrRemoveFromSymList(sym, list);
    }
    if (!removed)
        return 0;
    tagSYMLIST **freeList = &tls_3b8;
    removed->next = *freeList;
    *freeList = removed;
    return 1;
}

// @ 0x100f4ab0 open 89% schedule: with layout 0,2,3,4,1 the list head loads before the symbol store instead of after
tagSYMBOL *SsrAddInitializerSeg(tagSYMBOL *sym)
{
    rwlock *volatile &lock = global_symtab_lock;
    AutoWriteLock guard(lock, 0, 0);
    tagSYMBOL *found = SsrFindInitializerSeg(sym);
    if (!found) {
        tagSYMLIST *item = (tagSYMLIST *)getmem(31, sizeof(tagSYMLIST));
        item->symbol = sym;
        item->next = g_103e821c;
        g_103e821c = item;
        found = sym;
    }
    return found;
}
