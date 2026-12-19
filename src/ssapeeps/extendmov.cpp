#include <stddef.h>

enum TyBaseType { TY_UNKNOWN = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0, TY_ALIGN_8 = 8 };

class TupleType {
public:
    unsigned bits;
    void __thiscall Init(TyBaseType, unsigned short, TyFEAlign);
};

// The record holding the register number.
struct RegInfo {
    char field_0[0x20];
    unsigned number;                // +0x20
};

struct tagSYM {
    char field_0[8];
    unsigned char opcode;           // +8
    char pad[3];
    RegInfo *info;                  // +0xc
};

extern __declspec(thread) char *tls_113f4;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    char field_d[3];
    TupleType type;                 // 0x10
    char field_14[0x14];
    tagSYM *reg;                    // 0x28
    char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

unsigned __fastcall MapOpcode(unsigned op);
tagSYM *__fastcall RegGetSubReg(tagSYM *base, int subreg, int flag);
void __fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int flag);

extern __declspec(thread) char tls_8[];

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tls_113f4) &State_113f4()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(decltype(tls_113f4) *)(state + 0x113ec);
}

// @ 0x101add10 open 76% frame: the original keeps t at [ebp-4] and the type at [ebp-8] with a 0xc frame; ours uses a push and 0x4
void __fastcall PpSsaExtendMov(Tuple *t)
{
    unsigned align = 0x161;
    t->opcode = MapOpcode(0x161);
    TupleType ty;
    ty.Init((TyBaseType)((t->type.bits >> 12) & 0x1f), 8, (TyFEAlign)align);
    Tuple *dst = t->dst;
    t->type.bits = ty.bits;
    unsigned index = dst->reg->info->number;
    index *= 0x64;
    index += (unsigned)State_113f4();
    dst->reg = RegGetSubReg((tagSYM *)index, 0x40, 0);
    SzoRetypeLeaf(dst, ty, 0);
}
