// Lowering decisions in mdmisc.obj: retype-fault avoidance, immediate-to-register
// replacement, parameter adjustment, parameter home locations and branch lengths.
#include "tuple.h"

struct tagFUNC;
struct tagSYM;

extern __declspec(thread) int tls_index;
extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) char *tls_116b0;

// The mdmisc view of an instruction. Field 0x1c is a byte of flags here.
#pragma pack(push, 1)
struct MdTuple {
    void *vtable;            // 0
    MdTuple *next;           // 4
    int opcode;              // 8
    unsigned char kind;      // c
    unsigned char flags;     // d
    unsigned char field_e;   // e
    unsigned char cond;      // f
    unsigned type;           // 10
    int field_14;            // 14
    MdTuple *prev;           // 18
    unsigned char field_1c;  // 1c
    unsigned char field_1d;  // 1d
    unsigned short field_1e; // 1e
    unsigned short line;     // 20
    unsigned short field_22; // 22
    int field_24;            // 24
    tagSYM *reg;             // 28
    int field_2c;            // 2c
    MdTuple *src;            // 30
    MdTuple *dst;            // 34
    int field_38;            // 38
    int field_3c;            // 3c
};
#pragma pack(pop)

struct MdFuncInner { char pad[0x1c]; MdTuple *first; };
struct MdFuncWrap { MdFuncInner *body; };
struct tagFUNC { char pad[8]; MdFuncWrap *field_8; };

struct MdSym {
    char pad[0x20];
    unsigned long field_20;  // 20
    MdSym *field_24;         // 24
    int field_28;            // 28
    MdSym *field_2c;         // 2c
    int field_30;            // 30
    MdSym *field_34;         // 34
};

extern unsigned long MapOpcode(unsigned long);
extern MdTuple *MakePhysReg(unsigned long, int, tagSYM *);
extern MdTuple *ReplaceSrc(MdTuple *, MdTuple *, MdTuple *);
extern MdTuple *MakeBinary(unsigned long, int, MdTuple *, MdTuple *, void *, MdTuple *);
extern MdTuple *MakeUnary(unsigned long, int, MdTuple *, MdTuple *, void *, MdTuple *);
extern void InsertBefore(MdTuple *, MdTuple *);
extern void InsertAfter(MdTuple *, MdTuple *);
extern tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
extern unsigned g_103fa818;
extern unsigned g_103fa820;
extern unsigned g_103fa808;
extern unsigned g_103fa804;
extern unsigned g_103fa810;
extern unsigned g_103fa814;
extern int g_1014180c[];
extern unsigned char g_10141814[];
extern int g_102dc3b3[];
extern unsigned char g_102dc3bb[];
extern int g_100c0954[];
extern unsigned char g_100c096c[];
extern int Vex_Opcodes[];
extern int decode(int, int, int, int, int, int *, ...);

#define INSERT ((void *)0)

void __fastcall MdmAvoidRetypeFaults(tagFUNC *func);

// @ 0x101416a0 open other: opcode range/jump-table decisions and TLS register test not reproduced
int __fastcall MdmCanReplaceImmedWithReg(Tuple *t, Tuple *imm, tagSYM *sym)
{
    MdTuple *mt = (MdTuple *)t;
    MdTuple *mi = (MdTuple *)imm;
    unsigned op = mt->opcode;
    if (op == 0 || op >= 0x4f5)
        return 0;
    if (mi->field_1c & 0x80)
        return 0;
    if (op >= 0x215 && op <= 0x24c) {
        unsigned char b = g_10141814[op - 0x215];
        return g_1014180c[b] ? 1 : 0;
    }
    if (op >= 0x2d4 && op <= 0x384) {
        unsigned char b = g_102dc3bb[op - 0x2d4];
        return g_102dc3b3[b] ? 1 : 0;
    }
    switch (op) {
    case 0x82: return 0;
    case 3: case 0x29e: case 0x3b1: case 0x3ba: case 0x3ce: case 0x3d2:
    case 0x439: case 0x44b: case 0x46e: case 0x475: case 0x47c: case 0x4c1:
    case 0x4c4: case 0x4ca: case 0x4cc: case 0x4e4: case 0x4f2:
        return 1;
    case 0x11: case 0x17: case 0x7f: case 0x170: case 0x1b2: case 0x1c8:
    case 0x1eb: case 0x275: case 0x28d: case 0x2bb: case 0x2be: case 0x3ab:
    case 0x3d6: case 0x432: case 0x447: case 0x46c: case 0x472: case 0x4c9:
        return 0;
    case 0x254: case 0x256: case 0x26d: case 0x287:
        return 0;
    default:
        break;
    }
    if (op >= 0x3ad) {
        if (op <= 0x3b0) return 0;
        return 1;
    }
    if (op == 0x2f3 || op == 0x2f4 || op == 0x2f7 || op == 0x2fb)
        return 1;
    if (op >= 0x2b8)
        return 1;
    if (op >= 0x250) {
        if (op >= 0x252 && op <= 0x29e) return 1;
        return 0;
    }
    if (op >= 0xf4) {
        if (op == 0xf8 || op == 0x200 || op == 0xf6) return 0;
        return 1;
    }
    return 1;
}

void __fastcall MdmAdjustRegParams(tagFUNC *func);

int __fastcall MdmUsesOneParamHomeLocation(tagFUNC *func, tagSYM *sym, int n);

void __fastcall MdPrepAdjustBranchLength(tagFUNC *func);
