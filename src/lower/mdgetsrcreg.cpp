// Lowering: the register class an operand of a machine instruction must use.
#include "tuple.h"

extern __declspec(thread) unsigned char tls_0[];
extern __declspec(thread) tagSYM *tls_113f4;

tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int lo8, int zero);

struct LowerSym {
    TupleType type;
    char pad4[8];
    void *field_c;
    char pad10[8];
    void *field_18;
    void *field_1c;
    unsigned long field_20;
    LowerSym *field_24;
    long field_28;
    char pad2c[0x14];
    void *field_40;
};

static inline unsigned char *state() { return (unsigned char *)tls_113f4; }
static inline tagSYM *regAt(int off) { return (tagSYM *)(state() + off); }

// @ 0x1019d480 open other: the opcode-to-register-class table and its cold-block placement differ; every range is handled
tagSYM *LoMdGetSrcRegConstraint(Tuple *t, int n)
{
    unsigned op = (unsigned)t->opcode;
    unsigned type = t->type.bits & 0xfff;

    if (op > 0x20d) {
        if (op == 0x20e || op == 0x20f) {
            if (n == 1) return regAt(0x1388);
            return 0;
        }
        if (op == 0x28b || op == 0x289) return regAt(0x320);
        if (op == 0x28a || op == 0x288 || op == 0x216) return regAt(0x2bc);
        if (op >= 0x29c && op <= 0x2c8) {
            if (op == 0x2c7 && n == 1) return regAt(0x76c);
            if (op == 0x2c9 || op == 0x2ca || op == 0x2cb) return regAt(0x6a4);
            if (n == 0) return regAt(0xdac);
            if (n == 2) return regAt(0xce4);
        }
        if (op == 0x4e1 && n == 1)
            return RegGetSubReg(regAt(0x12c), (int)(type << 3), 0);
        if (op == 0x319 && n == 1) return regAt(0x708);
        switch (op) {
        case 0x221: return regAt(0xce4);
        case 0x225: return regAt(0xdac);
        case 0x222: return 0;
        default: break;
        }
        if (op >= 0x223 && op <= 0x225) return n ? regAt(0x1324) : 0;
        return 0;
    }

    if (op == 0x20d) return regAt(type == 4 ? 0x6a4 : 0x64);
    if (op == 0x13a) return regAt(0xdac);

    if (op <= 0xf3) {
        if (op == 0xf4) return n ? regAt(0x12c) : 0;
        return 0;
    }

    if (op <= 0x13a) {
        switch (op) {
        case 0xf8: return regAt(0x64);
        case 0xf4: return regAt(0x12c);
        case 0x121: return regAt(0x12c);
        case 0x128: return n == 2 ? regAt(0x12c) : regAt(0x64);
        case 0x12e: return 0;
        default: break;
        }
        if (type == 1) return regAt(0x64 + (int)(type << 3));
        if (type == 4) return regAt(0x6a4);
        if (n == 2) return RegGetSubReg(regAt(0x12c), (int)(type << 3), 0);
        return regAt(0x64);
    }

    if (op == 0x13b || op == 0x13c) return n ? regAt(0xce4) : 0;
    if (op >= 0x203 && op <= 0x20c) {
        if (op >= 0x209 && op <= 0x20c) return regAt(0xc8);
        return n ? regAt(0x12c) : 0;
    }
    if (op == 0x155 || op == 0x16a || op == 0x176) return regAt(0x12c);
    if (op == 0x4e1) return regAt(0x12c);
    return 0;
}
