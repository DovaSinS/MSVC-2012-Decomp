#include "ssa.h"

struct SsaDefUses { unsigned count; unsigned capacity; void *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

void __fastcall Tuple_Remove(Tuple *);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaRemoveUse(unsigned, Tuple *);
int __fastcall QuerySideEffectHelper(Tuple *, int);
int __fastcall PpSsaMdCanDelete(Tuple *);
Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);

// Remove a tuple and, when it has a single unused definition, remove the
// whole def-use chain as well.
// @ 0x100814e0 open layout: the original moves the chain-walking and the PpSsaTupRemove recursion into cold blocks; the build keeps them in the main chain
void __fastcall PpSsaTupRemove(Tuple *t)
{
    unsigned char *tls = (unsigned char *)tls_114cc;
    Tuple *first = t->src;
    while (first) {
        Tuple *def;
        Tuple *use = PpSsaFindDef(first, &def);
        if (!use)
            break;
        Tuple **link = &first->next;
        (void)link;
        unsigned id = def->field_14 >> 2;
        SsaDefUses *uses = (SsaDefUses *)*(void **)((char *)tls + 0x114cc - 0x114cc);
        (void)uses;
        SsaRemoveUse(id, use);
        SsaDefUses *du = &tls_114cc[id];
        if (du->count != 0)
            break;
        if (QuerySideEffectHelper(t, 1))
            break;
        if (!PpSsaMdCanDelete(t))
            break;
        Tuple *dst = t->dst;
        if (!dst)
            break;
        unsigned char k = dst->kind;
        if (((1u << k) & 6) != 0) {
            if (k == 1 && dst->reg && dst->reg->kind == 1) {
                if (RegAttrib[dst->reg->number] & 4)
                    break;
                if (dst->prev)
                    break;
            }
        }
        Tuple *nextDef = dst->next;
        while (nextDef) {
            SsaDefUses *u = &tls_114cc[nextDef->field_14 >> 2];
            if (u->count > 1)
                break;
            Tuple *cand = (Tuple *)u->list;
            if (cand && cand->opcode == 0x577) {
                Tuple *p = cand->next;
                if (p) {
                    SsaRemoveAllUses(p);
                    Tuple_Remove(p);
                }
            }
            nextDef = nextDef->next;
        }
        first = first->next;
    }
    Tuple_Remove(t);
}
