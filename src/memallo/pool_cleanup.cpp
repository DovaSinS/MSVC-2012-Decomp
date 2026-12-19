#include <stdlib.h>
#include <string.h>
#pragma intrinsic(strlen)

union _SLIST_HEADER;
class NoValidation;
template<class T, class V> class AccessControlled;
extern "C" __declspec(dllimport) void *__stdcall InterlockedPushEntrySList(void *, void *);
char *getmem(unsigned, unsigned);

struct pool {
    pool *next;
    unsigned size;
};
struct pool_header {
    pool *first;
    unsigned field_4, field_8, field_c, field_10;
};
struct MEMALLO {
    static AccessControlled<_SLIST_HEADER, NoValidation> FreedPools;
    pool_header pools[47];
    char field_3ac[0x9c];
    unsigned field_448[47], field_504[47], field_5c0[47];
};

// @ 0x10060090 forced 0,1,2,7,8,9,10,11,12,3,4,6,5; speed off; copyprop L6#1 off
void freelst(MEMALLO *, pool_header *header)
{
    pool *first = header->first;
    pool *p = first;
    pool *prev = 0;
    pool *next;
    for (; p; p = next) {
        next = p->next;
        if (p->size > 0xff8) {
            if (prev)
                prev->next = next;
            else
                first = next;
            free(p);
        } else {
            prev = p;
        }
    }
    if (prev) {
        while (first) {
            next = first->next;
            InterlockedPushEntrySList(&MEMALLO::FreedPools, first);
            first = next;
        }
    }
}

// @ 0x100fb4b0 forced 0,1,4,5,2,3
void realfreeallpools(MEMALLO *allocator)
{
    for (int i = 0; i < 47; ++i) {
        pool_header *header = &allocator->pools[i];
        pool *p = header->first;
        while (p) {
            pool *next = p->next;
            free(p);
            p = next;
        }
        header->first = 0;
        header->field_4 = header->field_8 = 0;
        header->field_c = header->field_10 = 0;
        allocator->field_448[i] = 0;
        allocator->field_504[i] = 0;
        allocator->field_5c0[i] = 0;
    }
}

// @ 0x100ee4a0 exact
char *pstrconcatdup(const char *left, const char *right, int)
{
    unsigned a = strlen(left);
    unsigned b = strlen(right);
    char *result = getmem(4, a + b + 1);
    memcpy(result, left, a);
    memcpy(result + a, right, b + 1);
    return result;
}
