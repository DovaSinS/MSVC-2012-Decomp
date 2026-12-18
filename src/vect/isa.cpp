// Vectoriser: insert runtime ISA checks around a vector loop.
#include "vect.h"
#include "vnf.h"
#include <intrin.h>

extern "C" {
    extern int tls_index;
    extern void *IsaAvailableSymbol;
    Tuple *__fastcall VNF_InsertStmtBlock(tagFUNC *func, void *block, Tuple *stmt);
    Tuple *__fastcall MakeUserVar(void *sym);
    void __fastcall SSSetPASIndex(Tuple *t, unsigned index);
    Tuple *__fastcall MakeIntConstValue(int value, int width);
    Tuple *__fastcall MakeTmpCompareValue(int opcode, int, Tuple *a, Tuple *b);
    Tuple *__fastcall MakeBranchValue(int opcode, Tuple *cond, Tuple *target, int, int);
    void __fastcall PogoSetBranchInfo(Tuple *branch, int a, int b);
    void __fastcall PogoSetBranchProb(Tuple *branch, int a, int b);
}
enum ISA_AVAILABILITY { ISA_AVAILABILITY_MIN = 0 };

struct VectBlock { char pad[0x18]; Tuple *marker; };

// @ 0x101b1280 open layout: rare blocks were moved away; the TLS flags and inline constants also differ
bool __fastcall VECT_IsaRuntimeChecks(tagFUNC *func, Tuple *t, Tuple *t2, ISA_AVAILABILITY avail)
{
    (void)t2;
    char *base = *(char **)(__readfsdword(0x2c) + tls_index * 4);
    unsigned char *flags = *(unsigned char **)(base + 0x850) + 0x360;
    if (flags[3] != 0 || flags[4] != 0 || (int)avail <= 1)
        return false;

    void *block = Tuple::FindBlock(t);
    Tuple *marker = ((VectBlock *)block)->marker;
    Tuple *stmt = VNF_InsertStmtBlock(func, block, marker->next);
    Tuple *sym = MakeUserVar(IsaAvailableSymbol);
    SSSetPASIndex(*(Tuple **)((char *)sym + 0x24), 1);
    Tuple *constant = MakeIntConstValue((int)avail, 0);
    Tuple *compare = MakeTmpCompareValue(0x53d, 0, sym, constant);
    Tuple *branch = MakeBranchValue(0x546, compare, stmt, 3, 0);
    if (*(int *)(base + 0x1073c) == 2) {
        PogoSetBranchInfo(branch, 0, 3);
        PogoSetBranchProb(branch, 1, (int)block);
    }
    return true;
}
