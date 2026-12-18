// Collecting the initialization values of a symbol, under the symbol-table lock.
#include "internal.h"

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;
extern __declspec(thread) int tls_index;
extern __declspec(thread) void *tls_dcc4;

tagBV *__fastcall ItfFindInitValueRec(tagSYMBOL *sym);
tagBV *__fastcall ItfInsertInitValueRec(tagSYMBOL *sym);
tagSYMBOL *__fastcall SsrInitSymLookup(tagSYMBOL *sym, tagSYMBOL *parent, int flag);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
unsigned char __fastcall SbvTestAndSetBit(tagBV *bv, unsigned bit);
void __fastcall SbvOr(tagBV *dst, tagBV *src);

struct InitRec { char pad[0x37]; void *field_37; };
struct InitNode {
    void *next;
    void *field_4;
    tagSYMBOL *field_8;
    unsigned field_28;
    unsigned char byte_34;
    unsigned char byte_20;
    unsigned char byte_b;
};

// @ 0x1012d2d0 open layout: 36 of the original's bytes are in a cold area — the recursive `ItfGetInitValues`/`SbvOr` tail is moved away and needs its block placement proven with c2force, which is not available here. The lock is also held through a stack slot in the original while this build keeps it in a register, and the field_37 list walk has a different branch order.
tagBV *__fastcall ItfGetInitValues(tagSYMBOL *sym)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    tagBV *bv = ItfFindInitValueRec(sym);
    if (bv) {
        lock->Release();
        return bv;
    }
    bv = ItfInsertInitValueRec(sym);
    InitNode *node = (InitNode *)((InitRec *)sym)->field_37;
    while (node) {
        if (!*(int*)node->next) {
            tagSYMBOL *found = SsrInitSymLookup((tagSYMBOL *)node->field_8, sym, 0);
            if (*(unsigned char *)((char *)found + 0x34) == 1) {
                InitNode *next = (InitNode *)node->field_4;
                if (next) {
                    if (!SbvTestAndSetBit(bv, node->field_28) && (*(unsigned char *)((char *)found + 0x20) & 0x80)) {
                        tagSYM *be = SSGetBESym(found);
                        if (be && (*(unsigned char *)((char *)be + 0xb) & 0x80)) {
                            tagBV *sub = ItfGetInitValues(found);
                            SbvOr(bv, sub);
                        }
                    }
                }
                node = (InitNode *)node->field_4;
                continue;
            }
            node = (InitNode *)node->field_4;
            continue;
        }
        node = (InitNode *)node->field_4;
    }
    lock->Release();
    return bv;
}
