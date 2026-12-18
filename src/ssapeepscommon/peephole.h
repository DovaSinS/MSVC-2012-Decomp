// Shared declarations for the late SSA peepholes in ssapeepscommon.obj.
#pragma once
#include "ssa.h"

struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    void *list;                     // 0x08
};

struct tagSYM {
    char field_0[0xc];              // 0x00
    unsigned char kind;             // 0x0c
    char pad[0x13];                 // 0x0d
    int field_20;                   // 0x20
};

struct LOOPEQS {
    char dummy[8];
};

enum TyBaseType { TYBASE_DEFAULT = 0 };
struct TupleType {
    unsigned value;                 // 0x00
    TupleType(TyBaseType, unsigned short);
    static bool __fastcall EquivType(const TupleType &, const TupleType &);
};

extern const unsigned long RegAttrib[];
extern const __int64 Opcode_dope[];
extern const unsigned char Opcode_oprnum[];
extern const __int64 BIT_masks[];
extern const __int64 BIT_clear_masks[];
extern const __int64 g_100013b4[];
extern const __int64 g_100011b4[];
extern char g_10006910[];
extern int g_103e7370;
extern int g_103e736c;
extern int g_103e7368;
extern int g_103fa2b4;

// Most of c2's mutable state is thread local.  Each name states its byte offset
// in the thread's block (see AGENTS.md, "How names are checked").
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) char *tls_113f4;     // base of the register-symbol table (0x64-byte slots)
extern __declspec(thread) int *tls_114c4;
extern __declspec(thread) SsaDefUses *tls_114cc;
extern __declspec(thread) int tls_115ac;
extern __declspec(thread) __int64 *tls_11ccc;
extern __declspec(thread) int *tls_11cd4;
extern __declspec(thread) char *tls_122dc;

// Inline operand-kind tests the compiler emits as shifts of one.
__forceinline bool IsReg12(unsigned char k)  { return ((1u << k) & 0x6) != 0; }
__forceinline bool IsReg56(unsigned char k)  { return ((1u << k) & 0x60) != 0; }
__forceinline bool IsRegMem(unsigned char k) { return ((1u << k) & 0x66) != 0; }
