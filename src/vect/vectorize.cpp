// Vectoriser: top-level driver.
#include "vect.h"
#include "vnf.h"
#include <intrin.h>
#include <string.h>

extern "C" {
    extern int tls_index;
    void __fastcall Init();
    void __fastcall sub_101e8880(tagFUNC *func);
    void __fastcall sub_10165270(tagFUNC *func, int);
    void __fastcall LurClearVisited(tagFUNC *func);
    bool __fastcall DD_BuildGraph(tagFUNC *func);
    void __fastcall DD_BuildSCC(tagFUNC *func);
    void __fastcall VNF_Init(tagFUNC *func);
}
extern "C" void __fastcall sub_10164b10(tagFUNC *, Tuple *);
extern "C" void __fastcall sub_10161e90(tagFUNC *, Tuple *);
extern "C" void __fastcall sub_10163a80(tagFUNC *, Tuple *);
extern "C" void __fastcall sub_10163b40(tagFUNC *, Tuple *);
extern "C" void __fastcall sub_10163be0(tagFUNC *, Tuple *);
extern const char *g_1002a634;

struct VecSymbol { char pad[0xb2]; int nameFilter; };
struct VecBlock { char pad[0x1c]; Tuple *marker; Tuple *last; };

// @ 0x101637f0 open layout: rare blocks were moved away; the local block order does not match
void __fastcall Vectorize(tagFUNC *func)
{
    Init();
    char *base = *(char **)(__readfsdword(0x2c) + tls_index * 4);
    base[0xf5b5] = 0;
    VecSymbol *sym = *(VecSymbol **)func;
    if (sym->nameFilter != 0) {
        if (!strstr(*(const char **)((char *)sym + 4), g_1002a634))
            return;
    }
    VNF_Init(func);
    if (*(void **)((char *)func + 0x10) == 0)
        VNF_ConstructDoLoopGraph(func, 1);
    VNF_WalkLoopsHelper(func, (Tuple *)*(void **)((char *)func + 0x10),
                        (VNFWalkCallback)VNF_TransformToTuple);

    for (Tuple *p = *(Tuple **)func->field_10; p; p = p->next) {
        p->flags &= ~4;
        VecBlock *b = (VecBlock *)p->block;
        (void)b;
    }

    if (*(int *)(base + 0x1073c) == 2) {
        *(int *)(base + 0x1074c) = 0;
        *(int *)(base + 0x10760) = 1;
    }
    sub_101e8880(func);
    if (base[0xf5b6] == 0)
        VNF_RepairDoLoops(func);
    base[0xf5d5] = 0;
    LurClearVisited(func);
    if (!DD_BuildGraph(func))
        return;
    DD_BuildSCC(func);
    Tuple *loops = (Tuple *)*(void **)((char *)func + 0x10);
    VNF_WalkLoopsHelper(func, loops, (VNFWalkCallback)sub_10164b10);
    VNF_WalkLoopsHelper(func, loops, (VNFWalkCallback)sub_10161e90);
    LurClearVisited(func);
    sub_10165270(func, 0x80);
    VNF_WalkLoopsHelper(func, loops, (VNFWalkCallback)sub_10163a80);
    VNF_WalkLoopsHelper(func, loops, (VNFWalkCallback)sub_10163b40);
    VNF_WalkLoopsHelper(func, loops, (VNFWalkCallback)sub_10163be0);
    VNF_InitStmtForm(func);
    VNF_ConstructDoLoopGraph(func, 1);
    base[0xf5d4] = 0;
    if (*(unsigned *)(*(char **)(base + 0x850) + 0x398) & 0x400000)
        *(int *)(base + 0x1073c) = 2;
    GoptRebuildFlowGraph(func, 0);
}
