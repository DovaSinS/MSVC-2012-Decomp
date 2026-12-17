// Declarations for the helpers cgintrin.obj calls.  The helpers live in other object files and have public
// names; naming them by address keeps the references honest without having to repeat every overload's mangling.
#pragma once

struct tagSYM;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    int opcode;                   // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;        // 0x0e
    unsigned char condition;      // 0x0f
    TupleType type;               // 0x10
    int field_14;                 // 0x14
    Tuple *prev;                  // 0x18
    tagBLOCK *block;              // 0x1c
    unsigned short line;          // 0x20
    unsigned short field_22;      // 0x22
    tagSYM *field_24;             // 0x24
    int field_28;                 // 0x28
    int field_2c;                 // 0x2c
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    unsigned char field_38[0x10]; // 0x38
    unsigned short field_48;      // 0x48
};

struct tagSYM {
    unsigned char field_0[0x18];
    void *field_18;
};

typedef void (__fastcall *TupleFn)(Tuple *, Tuple *);

// The helper functions, by their address in c2.dll.
extern "C" void __fastcall sub_10111510(Tuple *, Tuple *);          // InsertBefore
extern "C" void __fastcall sub_100db600(Tuple *, Tuple *);          // InsertAfter
extern "C" Tuple *__fastcall sub_10047d60(unsigned);                // MakeSymSet
extern "C" Tuple *__fastcall sub_100cec10(TupleType);               // MakeTmpVar
extern "C" Tuple *__fastcall sub_100da230(TupleType, Tuple *, Tuple *, TupleFn, Tuple *); // MakeUnary
extern "C" Tuple *__fastcall sub_10102860(TupleType, Tuple *, TupleFn, Tuple *);          // MakeUnaryNoDst
extern "C" Tuple *__fastcall sub_100c0170(TupleType, Tuple *, TupleFn, Tuple *);          // MakeTmpUnary
extern "C" Tuple *__fastcall sub_10093630(TupleType, Tuple *, Tuple *, Tuple *, TupleFn, Tuple *); // MakeBinary
extern "C" Tuple *__fastcall sub_100bf6e0(TupleType, Tuple *, Tuple *, TupleFn, Tuple *); // MakeTmpBinary
extern "C" Tuple *__fastcall sub_10044d70(TupleType, Tuple *, Tuple *, Tuple *, Tuple *, TupleFn, Tuple *); // MakeMultiSrc
extern "C" Tuple *__fastcall sub_1014df50(TupleType, Tuple *, TupleFn, Tuple *);          // MakeInstrNoSrc
extern "C" Tuple *__fastcall sub_100b0030(TupleType);               // MakePhysReg
extern "C" Tuple *__fastcall sub_10150fa0(TupleType);               // MakePhysRegTmpReg
extern "C" Tuple *__fastcall sub_101e76e0(TupleType);               // MakePhysRegTmpVar
extern "C" Tuple *__fastcall sub_100bb850(TupleType);               // MakeExcept
extern "C" Tuple *__fastcall sub_10093320(TupleType, tagSYM *, tagSYM *); // MakeReg
extern "C" Tuple *__fastcall sub_100cf500(TupleType, tagSYM *);     // MakeSym
extern "C" Tuple *__fastcall sub_100ae7a0(TupleType, __int64);      // MakeIntConst
extern "C" Tuple *__fastcall sub_100643e0(TupleType, tagSYM *, __int64, Tuple *, Tuple *, unsigned, unsigned __int64); // MakeIndir
extern "C" Tuple *__fastcall sub_100bebc0(Tuple *, Tuple *);        // AppendSrc
extern "C" Tuple *__fastcall sub_100bfc70(Tuple *, Tuple *);        // AppendDst
extern "C" Tuple *__fastcall sub_10046c20(TupleType);               // LoMakeTmpVarReg
extern "C" Tuple *__fastcall sub_10153fe0(Tuple *, Tuple *, TupleType, Tuple *); // LoForceOprToType
extern "C" unsigned __fastcall sub_10146e50(Tuple *);               // LoMOVorLEA
extern "C" unsigned __fastcall sub_10153c00(Tuple *);               // MscGetSrcPasIndex
extern "C" unsigned __fastcall sub_10153c20(Tuple *);               // MscGetDstPasIndex
extern "C" tagSYM *__fastcall sub_10066c50(tagSYM *, tagSYM *, int, int); // RegGetSubReg
extern "C" tagSYM *__fastcall sub_101b0ff0(tagSYM *, tagSYM *, int, int); // RegGetSubRegIfCan
extern "C" bool __fastcall sub_100cce90(TupleType, TupleType &, TupleType &); // EquivType
extern "C" tagSYM *__fastcall sub_10148340(tagSYM *, tagSYM *, TupleType, unsigned __int64); // SymMakeEquiv
extern "C" tagSYM *__fastcall sub_100a7370(TupleType);              // SymMakeTmpVar
extern "C" unsigned __fastcall sub_100c0750(unsigned);              // MapOpcode
extern "C" void __fastcall sub_1015a920(Tuple *);                   // ChangeToExtract
extern "C" bool __fastcall sub_100a2ad0(Tuple *, TupleType);        // IsCompatibleWith
extern "C" Tuple *__fastcall sub_10151250(Tuple *, int, Tuple **);  // CgiExpandMMIntrin
extern "C" Tuple *__fastcall sub_1019bd40(Tuple *, void *);         // MakeRegSet
extern "C" void __cdecl error(int, ...);

// Globals, named by address.
extern "C" int g_103fa5bc;
extern "C" int g_103fa5c4;
extern "C" int g_103fa5cc;
extern "C" int g_103fa5d4;
extern "C" int g_103fa5dc;
extern "C" int g_103fa5e0;
extern "C" int g_103fa5e4;
extern "C" int g_103fa5ec;
extern "C" int g_103fa5e8;
extern "C" int g_103fa608;
extern "C" int g_103f99a4;                          // FWvmSafe
extern "C" unsigned __tls_index;
extern __declspec(thread) int tls_dcf4;             // TLS flag used by the VM-safe checks
extern __declspec(thread) int tls_dce4;
