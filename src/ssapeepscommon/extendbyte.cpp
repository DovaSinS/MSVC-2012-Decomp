#include "ssa.h"

struct SsaDefUses { unsigned count; unsigned capacity; void *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;

unsigned __fastcall Init(unsigned *out, unsigned width, unsigned count);
SsaRegister *__fastcall RegGetSubReg(unsigned addr, int lo, int hi, int extra);
void __fastcall SzoRetypeLeaf(Tuple *t, unsigned type, int *out);
void __fastcall SsaRemoveUse(unsigned id, Tuple *use);
void __fastcall SsaAddUse(unsigned id, Tuple *use);

// Widen a byte register definition to a word by retyping its leaf and
// moving the uses over to the widened definition.
// @ 0x1019b320 open regalloc: the original keeps def-use indices in ebx/esi and rotates them through the stack slots; the build uses a different register plan
int __fastcall PpSsaExtendByteToWord(Tuple *t, Tuple **out)
{
    Tuple *src = t->dst;
    unsigned bits = (src->type >> 12) & 0x1f;
    unsigned type = 0;
    Init(&type, bits, 4);
    t->type = type;
    unsigned addr = 0;
    Tuple *reg = src->src;
    if (reg && reg->reg)
        addr = reg->reg->number * 0x64;
    SsaRegister *sub = RegGetSubReg(addr, 0, 0x20, 0);
    src->reg = sub;
    int zero = 0;
    SzoRetypeLeaf(t->dst, zero, &zero);
    unsigned id = src->field_14 >> 2;
    SsaDefUses *du = &tls_114cc[id];
    if (du && du->count) {
    for (unsigned i = 0; i < du->count; ++i) {
        Tuple *use = ((Tuple **)du->list)[i];
        if (use->opcode != 0x52a)
            continue;
        if (((Tuple *)use->src)->src == src->src &&
            use->field_2c == t->field_2c) {
            unsigned uid = use->field_34->field_14 >> 2;
            SsaDefUses *ud = &tls_114cc[uid];
            if (ud->count <= i)
                continue;
            Tuple *target = ((Tuple **)ud->list)[i];
            SsaRemoveUse(uid, target);
            target->prev = t->dst;
            SsaAddUse(uid, target);
            if (((Tuple **)ud->list)[i] != target && i < ud->count)
                break;
        }
    }
    }
    *out = t;
    return 1;
}
