#include <stddef.h>

extern const unsigned char RegAttrib[];

struct tagSYM {
    char pad[8];
    unsigned char opcode;            // +8
    char pad2[0x14];
    unsigned number;                 // +0x20
};

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    volatile unsigned char kind;     // 0x0c
    char pad[3];
    unsigned type;                   // 0x10
    char pad2[4];
    Tuple *prev;                     // 0x18
    char pad3[0xc];
    tagSYM *reg;                     // 0x28
    char pad4[4];
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34

    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall PrependSrc(Tuple *t, Tuple *src);
};

unsigned __fastcall MapOpcode(unsigned op);
Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **def);
int __fastcall PpDstUse(Tuple *def, Tuple *src);
int __fastcall PpCanPropagateForward(Tuple *def, Tuple *src);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);

// @ 0x1019a1c0 open layout: the profiled build moves the opcode switch and the propagation path into cold blocks at 0x102cf1ce; ours keeps them inline
int __fastcall PpSsaSignExtend(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    unsigned char kind = src->kind;
    if (((1u << kind) & 6) == 0)
        return 0;
    if (kind != 1) {
        if (((1u << kind) & 0x60) == 0)
            return 0;
    } else {
        tagSYM *reg = src->reg;
        if (!reg || reg->opcode != 1)
            return 0;
        if (RegAttrib[reg->number * 4] & 4)
            return 0;
        if (!src->prev)
            return 0;
    }
    Tuple *def;
    if (!PpSsaFindDef(src, &def))
        return 0;
    unsigned defop = def->opcode;
    unsigned srcType = (unsigned short)src->type & 0xfff;
    if (defop == 0x15b || defop == 0x15c || defop == 0x15d) {
        unsigned defType = (unsigned short)def->dst->type & 0xfff;
        if (defType > srcType)
            return 0;
        if ((unsigned short)def->dst->type != (unsigned short)src->type)
            return 0;
        Tuple *ds = def->src;
        if (!ds || !ds->next || ds->next->kind != 7)
            return 0;
        if (t->opcode == 0x15b) {
            t->opcode = MapOpcode(0x160);
        } else {
            t->opcode = MapOpcode(t->opcode == 0x15d ? 0x161 : 0x161);
        }
        *out = t;
        return 1;
    }
    if (defop == 0x160 || defop == 0x161) {
        if (((unsigned short)def->dst->type ^ (unsigned short)src->type) & 0xfff)
            return 0;
        Tuple *ds = def->src;
        if (!ds || ds->kind != 1)
            return 0;
        if (PpDstUse(def, ds))
            return 0;
        if (!PpCanPropagateForward(def, ds))
            return 0;
        t->opcode = MapOpcode(def->opcode);
        SsaRemoveAllUses(t);
        Tuple::RemoveSrc(t, t->src);
        Tuple::PrependSrc(t, def->src);
        SsaAddAllUses(t);
        *out = t;
        return 1;
    }
    return 0;
}
