#include <stddef.h>

extern const unsigned char RegAttrib[];

struct tagSYM {
    char pad[8];
    unsigned char opcode;            // +8
    char pad2[0x14];
    unsigned number;                 // +0x20
};

struct UseList {
    unsigned count;                  // +0
};
extern __declspec(thread) UseList *tls_114cc;
extern __declspec(thread) char *tls_113f4;

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    volatile unsigned char kind;     // 0x0c
    char pad[3];
    unsigned type;                   // 0x10
    unsigned field_14;               // 0x14
    Tuple *prev;                     // 0x18
    char pad2[0xc];
    tagSYM *reg;                     // 0x28
    char pad3[4];
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34
};

unsigned __fastcall MapOpcode(unsigned op);
Tuple *__fastcall FindDstRegInterf(Tuple *t, tagSYM *reg);
int __fastcall PpSsaNotUseCarryOverflow(Tuple *t, Tuple *interf, int flag);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall RemoveDst(Tuple *t, Tuple *dst);
void __fastcall SsaAddAllUses(Tuple *t);

// @ 0x10196500 open layout: the profiled build moves the kind-2 and register-class paths into cold blocks; ours falls through
int __fastcall PpSsaSubToCmp(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    unsigned char kind = dst->kind;
    if (((1u << kind) & 6) == 0)
        return 0;
    if (kind != 1)
        return 0;
    tagSYM *reg = dst->reg;
    if (!reg || reg->opcode != 1)
        return 0;
    if (RegAttrib[reg->number * 4] & 4)
        return 0;
    if (!dst->prev)
        return 0;
    if (reg->number == 5)
        return 0;
    unsigned idx = dst->field_14 >> 2;
    if (tls_114cc[idx].count == 0)
        return 0;
    char *table = tls_113f4 + 0x89e4;
    Tuple *interf = FindDstRegInterf(t, (tagSYM *)table);
    if (!PpSsaNotUseCarryOverflow(t, interf, 0))
        return 0;
    t->opcode = MapOpcode(0x32);
    SsaRemoveAllUses(t);
    RemoveDst(t, dst);
    SsaAddAllUses(t);
    *out = t;
    return 1;
}
