// Parallelisation: replace symbols with their user-variable equivalents.
#include "sym.h"
#include "vnf.h"
#include <string>

extern "C" {
    void *__fastcall BvAllocPbv(int);
    void __fastcall SbvSetBit(void *bv, unsigned long bit);
    int __fastcall SbvNextEx(void *bv, unsigned long *bit);
    void __fastcall SbvFree(void *bv);
    char *__fastcall pstrdup(const char *s);
    void *__fastcall newnametabwithname(char *name, int a, int b, int c, int d, int e, int f, int g);
    void *__fastcall SymMakeUserVar(void *nt);
    int __fastcall iltype(int type);
}

extern void *g_1002bad8;
extern const char *g_1002badc;

// @ 0x101e88c0 open other: std::string with UTCPoolAllocator cannot be reproduced with the public headers
void __fastcall PAR_ReplaceSyms(tagFUNC *func, tagBV *bv)
{
    (void)func; (void)bv;
}
