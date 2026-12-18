// Merging symbols that share an alias into one representative symbol.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) void *tls_ec44;

tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
void *__fastcall getmem(unsigned pool, unsigned bytes);

struct AliasNode {
    AliasNode *next;
    tagSYMBOL *sym;
};
struct AliasEntry {
    char pad[8];
    int opcode;
    char pad_c[0x1c];
    AliasNode *field_28;
};
struct FuncRec {
    char pad[0x1c];
    Tuple *first;
};
struct FuncSlots { FuncRec *rec; };
struct tagFUNC { char pad[8]; FuncSlots *field_8; };

// @ 0x101a0610 open layout: the original skips kind 0x16 tuples with a `je` into the loop tail, calls SSGetBESym twice on the same symbol (once for the test, once for the stored value) and places the getmem path on a cold branch; this build calls it once and keeps the loop in one block. The profile-driven order of the `Remove` and pragma-opcode tests also differs.
void __fastcall MergeAliasedSyms(tagFUNC *func)
{
    Tuple *t = func->field_8->rec->first;
    while (t) {
        if (t->kind != 0x16) {
            if (t->opcode == 0x598 || t->opcode == 0x599) {
                AliasEntry *e = (AliasEntry *)t;
                for (AliasNode *n = e->field_28; n; n = n->next) {
                    tagSYM *be = SSGetBESym(n->sym);
                    if (be && !(*(unsigned char *)((char *)be + 9) & 2)) {
                        AliasNode *p = (AliasNode *)getmem(8, 8);
                        p->sym = (tagSYMBOL *)SSGetBESym(n->sym);
                        p->next = *(AliasNode **)((char *)tls_ec44 + 0x38);
                        *(AliasNode **)((char *)tls_ec44 + 0x38) = p;
                    }
                }
            }
        }
        t = t->next;
    }
}
