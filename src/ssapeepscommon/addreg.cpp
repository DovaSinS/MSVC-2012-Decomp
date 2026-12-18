#include "ssa.h"

struct SsaUse { void *sym; Tuple *use; };
struct SsaDefUses { unsigned count; unsigned capacity; SsaUse *list; };

extern const unsigned long RegAttrib[];
extern __declspec(thread) SsaDefUses *tls_114cc;
extern __declspec(thread) char tls_1073c[4];
extern __declspec(thread) char tls_113f4[4];
extern int g_103e7370, g_103e736c, g_103e7368;

int __fastcall FindDstRegInterf(void *);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
Tuple *__fastcall FindMemRef(Tuple *, void *);
int __fastcall PpCanPropagateForward(Tuple *, Tuple *);
Tuple *__fastcall MakeIndir(unsigned, Tuple *, void *, int, Tuple *, int, int, unsigned char);
Tuple *__fastcall MakeEa(unsigned, Tuple *, void *, int, Tuple *, int, int, unsigned char);
Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
void __fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
void __fastcall set_ssa_DefNo(Tuple *, int);
void __fastcall ChangeLeafType(Tuple *, int);
void __fastcall PpSsaTupRemove(Tuple *);
Tuple *__fastcall RegGetSubReg(int, int, int);

// Fold a register copy into a memory operand.
// @ 0x100e8cb0 open other: reconstructed body is ~380 bytes shorter than the original; the retyping rewrite sequence differs
int __fastcall PpSsaAddReg(Tuple *t, Tuple **out)
{
    (void)out;
    if (*(int *)tls_1073c == 1)
        return 0;
    FindDstRegInterf(tls_113f4 + 0x89e4);
    unsigned defNo = t->dst->field_14 >> 2;
    if (tls_114cc[defNo].count != 0)
        return 0;
    if (t->dst->kind != 1 || !t->dst->reg || ((SsaRegister *)t->dst->reg)->kind != 1)
        return 0;
    if (t->src->kind != 1 || !t->src->reg || ((SsaRegister *)t->src->reg)->kind != 1)
        return 0;
    if (((SsaRegister *)t->dst->reg)->number != ((SsaRegister *)t->src->reg)->number)
        return 0;
    Tuple *reguse = (Tuple *)t->src->next;
    if (reguse->kind != 1 || !reguse->reg || ((SsaRegister *)reguse->reg)->kind != 1)
        return 0;
    if (RegAttrib[((SsaRegister *)reguse->reg)->number] & 4)
        return 0;
    if (!t->src->prev)
        return 0;
    if (((SsaRegister *)t->dst->reg)->number == 0x15)
        return 0;

    unsigned n = tls_114cc[t->dst->field_14 >> 2].count;
    for (unsigned i = 0; i < n; ++i) {
        SsaUse *u = &tls_114cc[t->dst->field_14 >> 2].list[i];
        Tuple *sym = (Tuple *)u->sym;
        Tuple *use = u->use;
        if (((unsigned short)sym->type & 0xfff) > ((unsigned short)t->type & 0xfff))
            return 0;
        unsigned cls = (unsigned)sym->type >> 12 & 0x1f;
        if (((1u << cls) & 0x1e) == 0)
            return 0;
        if (!(sym->flags & 0x80))
            return 0;
        void *mem = FindMemRef(use, 0);
        if (*(Tuple **)((char *)mem + 0x34) || *(Tuple **)((char *)mem + 0x2c))
            return 0;
        if (!PpCanPropagateForward((Tuple *)t->src->next, use))
            return 0;

        Tuple *old = t->src;
        Tuple *newt = t->dst;
        SsaRemoveAllUses(newt);
        Tuple *src1 = newt->src;
        Tuple *src2 = src1->next;
        if (newt->kind == 6) {
            Tuple *ind = MakeIndir(0x4ff, old->type ? old : t, 0, 0, t, 0, 0, *(unsigned char *)tls_113f4);
            newt = ind;
            if (((ind->flags ^ t->flags) & 0x2000))
                ind->flags ^= 0x2000;
            if (((t->flags ^ ind->flags) & 0x100))
                ind->flags ^= 0x100;
            ReplaceSrc(t, old, ind);
            set_ssa_DefNo(ind, 0);
            ind->field_14 = t->src->field_14;
        } else {
            Tuple *ea = MakeEa(0x4ff, t, 0, 0, t, 0, 0, 0);
            newt = ea;
        }
        SsaAddAllUses(newt);
        if (old)
            set_ssa_DefNo(old, 0);
        PpSsaTupRemove(t);
        return 1;
    }
    return 0;
}
