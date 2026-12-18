// Declarations shared by the late SSA peephole rewrites.
#pragma once
#include "ssa.h"

struct tagSYM { char pad[0xc]; unsigned long field_c; };
struct tagBV;
struct tagFUNC { char pad[0x458]; void *field_458; char pad2[0x4bc - 0x45c]; void *field_4bc;
                 char pad3[0x520 - 0x4c0]; void *field_520; };
struct TupleType { unsigned short type; char pad[6]; };
struct RegExtra { char pad[0xc]; void *field_c; char pad2[0x20 - 0x10]; unsigned number; };
struct FlagByte { char pad[0x398]; unsigned char flags; };

struct SsaUse { void *sym; Tuple *use; };
struct SsaDefUses { unsigned count; unsigned capacity; SsaUse *list; };

struct ThreadState {
    char pad0[0x850];
    void *p850;                              // 0x850
    char pad1[0xdccc - 0x854];
    void *pDccc;                             // 0xdccc
    char pad2[0xdd08 - 0xdcd0];
    int dd08;                                // 0xdd08
    char pad3[0x1073c - 0xdd0c];
    int mode;                                // 0x1073c
    char pad4[0x113f4 - 0x10740];
    tagFUNC *symTable;                       // 0x113f4
    char pad5[0x114cc - 0x113f8];
    SsaDefUses *defUses;                     // 0x114cc
};

extern __declspec(thread) ThreadState tls_state;
extern const unsigned long RegAttrib[];
extern unsigned long Opcode_dope[];

extern int __fastcall SymCmpSym(tagSYM *, tagSYM *);
extern int __fastcall MscIsTupCopy(Tuple *, int);
extern int __fastcall PpSsaCanRewrite(Tuple *, Tuple *, Tuple *);
extern int __fastcall PpSsaIsAGUOperationCandidate(Tuple *);
extern unsigned char __fastcall CCPTupCondcode(Tuple *);
extern int __fastcall PpDstUse(Tuple *, Tuple *);
extern int __fastcall PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
extern int __fastcall ItfPartialInterf(Tuple *, Tuple *);
extern int __fastcall PpSsaIndir1Overlaps2(Tuple *, Tuple *);
extern int __fastcall ItfMovableInRange(Tuple *, Tuple *);
extern int __fastcall MdmCanReplaceOperandWithReg(Tuple *, Tuple *, void *);
extern int __fastcall MdmCanReplaceRegWithImmed(Tuple *, Tuple *, void *);
extern unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
extern unsigned __fastcall MapOpcode(unsigned);

extern Tuple *__fastcall FindDstRegInterf(Tuple *, tagSYM *);
extern Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
extern Tuple *__fastcall FindMemRef(Tuple *, Tuple *, Tuple **);
extern void __fastcall SsaRemoveAllUses(Tuple *);
extern void __fastcall SsaAddAllUses(Tuple *);
extern void __fastcall PpSsaTupRemove(Tuple *);
extern void __fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
extern void __fastcall PpSsaTupReplaceSpecificDst(Tuple *, Tuple *, Tuple *);
extern void __fastcall PpSsaTupRemoveSrc(Tuple *);
extern void __fastcall PpSsaTupAppendSrc(Tuple *, Tuple *);
extern void __fastcall RemoveSrc(Tuple *, Tuple *);
extern void __fastcall RemoveDst(Tuple *, Tuple *);
extern Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
extern void __fastcall Unlink(Tuple *);
extern void __fastcall InsertAfter(Tuple *, Tuple *);
extern Tuple *__fastcall Copy(Tuple *, int);
extern int __fastcall CmpLeafs(Tuple *, Tuple *);
extern Tuple *__fastcall ChangeLeafType(Tuple *, TupleType);
extern Tuple *__fastcall SzoRetypeLeaf(Tuple *, TupleType, int);
extern Tuple *__fastcall RegGetSubReg(tagSYM *, tagSYM *, int, int);
extern Tuple *__fastcall MakeIntConst(TupleType, __int64);
extern Tuple *__fastcall MakeEa(unsigned, TupleType, tagSYM *, __int64, Tuple *, Tuple *);
extern void __fastcall PpSsaRetypeReg(Tuple *, TupleType);
extern void __fastcall set_ssa_DefNo(Tuple *, unsigned);
extern __int64 __cdecl allshl(__int64, unsigned char);
extern int __fastcall Init(TupleType *, unsigned, unsigned, unsigned);

// Common test: is `op` an integral operand with a usable reaching definition?
inline bool IsOperandWithDef(Tuple *op, Tuple **prevOut)
{
    unsigned char kind = op->kind;
    if (((1u << kind) & 0x66u) == 0)
        return false;
    if (kind == 1 && op->reg && op->reg->kind == 1 && (RegAttrib[op->reg->number] & 4))
        return false;
    Tuple *prev = op->prev;
    if (!prev)
        return false;
    *prevOut = prev;
    return true;
}
