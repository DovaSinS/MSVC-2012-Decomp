#include <stddef.h>

enum TyBaseType { TY_UNKNOWN = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0, TY_ALIGN_4 = 4 };

class TupleType {
public:
    unsigned bits;
    void __thiscall Init(TyBaseType, unsigned short, TyFEAlign);
};

extern const unsigned char RegAttrib[];

struct tagSYMBOL {
    char pad[0x20];
    unsigned number;                 // +0x20
};

// The register operand record.
struct tagSYM {
    char pad[8];
    unsigned char opcode;            // +8
    char pad2[3];
    tagSYMBOL *sym;                  // +0xc
    char pad3[0x10];
    unsigned number;                 // +0x20
};

extern __declspec(thread) char *tls_113f4;

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    volatile unsigned char kind;     // 0x0c
    char pad[3];
    TupleType type;                  // 0x10
    char pad2[0x14];
    tagSYM *reg;                     // 0x28
    char pad3[4];
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34
    Tuple *prev;                     // 0x38

    static Tuple *Copy(Tuple *, int);
};

unsigned __fastcall MapOpcode(unsigned op);
tagSYM *__fastcall RegGetSubReg(tagSYM *base, int subreg, int flag);
Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType ty);
int __fastcall PpSsaHigh32BitsZero(Tuple *t, int flag, int *unused);

// @ 0x1019f570 open layout: the profiled build moves the type-rewrite path into a cold block and folds the two register checks together
int __fastcall PpSsaMovzxd(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    if (!src || src->kind != 1)
        return 0;
    tagSYM *sr = src->reg;
    if (!sr || sr->opcode != 1)
        return 0;
    if (!dst || dst->kind != 1)
        return 0;
    tagSYM *dr = dst->reg;
    if (!dr || dr->opcode != 1)
        return 0;
    if (dr->sym != sr->sym)
        return 0;
    if (RegAttrib[sr->number * 4] & 4)
        return 0;
    if (!src->prev)
        return 0;
    if (!PpSsaHigh32BitsZero(src, 1, 0))
        return 0;
    t->opcode = MapOpcode(0x13b);
    TupleType ty;
    ty.Init((TyBaseType)(dst->type.bits >> 12 & 0x1f), 4, TY_ALIGN_4);
    t->type = ty;
    ChangeLeafType(dst, ty);
    unsigned num = dr->sym->number;
    num *= 0x64;
    num += (unsigned)tls_113f4;
    dst->reg = RegGetSubReg((tagSYM *)num, 0x20, 0);
    *out = t;
    return 1;
}
