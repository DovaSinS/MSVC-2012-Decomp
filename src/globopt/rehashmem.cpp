// Rehashing the memory operands of an instruction after a copy replacement.
#include "globopt.h"

extern __declspec(thread) unsigned char tls[0xe000];
extern int tls_index;

extern void *g_103e7930;

Tuple *MakeIntConst(TupleType type, __int64 value, void *pool);
Tuple *HshEnter(unsigned long opcode, TupleType type, Tuple *value);
void HshInsertKill(Tuple *sym, Tuple *value);
void HshAddToKillList(Tuple *sym, Tuple *value);
void AddIndir(Tuple *t, void *symset);

static int IsMemRef(Tuple *t)
{
    return t && (((1 << t->kind) & 0x60) != 0);
}

// @ 0x100cf160 open other: the original hoists the two source/destination chains into one loop with the constant and hash calls shared; this build keeps the duplicated tails and spills the instruction to its frame slot
void __fastcall GoptRehashMemRefs(Tuple *t)
{
    Tuple *leaf = t->src;
    if (!leaf)
        leaf = t->dst;

    while (leaf) {
        if (!IsMemRef(leaf)) {
            leaf = leaf->next;
            if (leaf)
                continue;
            leaf = t->dst;
            if (!leaf)
                return;
            continue;
        }

        Tuple *c = MakeIntConst(leaf->type, leaf->field_28, g_103e7930);
        Tuple *h = HshEnter(0x4fe, leaf->type, c);
        if (h->flags & 0x40) {
            if ((Tuple *)leaf->sym != h) {
                Tuple *old = (Tuple *)leaf->sym;
                leaf->sym = (tagSYM *)h;
                if (old && old->condSetterList) {
                    Tuple *l = old->condSetterList;
                    while (l && l->next != h)
                        l = l->next;
                    if (l && l->next == h)
                        HshInsertKill(old, h);
                    else
                        HshAddToKillList(old, h);
                } else {
                    HshInsertKill(old, h);
                }
                AddIndir(t, *(void **)(tls + 0xeabc));
            }
        } else {
            Tuple::Free(c);
        }
        leaf = leaf->next;
        if (!leaf)
            leaf = t->dst;
    }
}
