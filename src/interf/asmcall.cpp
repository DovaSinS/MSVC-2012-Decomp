// Adjusting a call's ASM info from its callee's bottom-up facts (interf.obj).
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) char tls_0[];

int CGNodes;
struct BottomUpInformation;
struct tagBV;
struct tagSSRTREE;
struct tagPAS;

tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
bool __fastcall get_ipSafeGlobalNotKilled(BottomUpInformation *bui);
tagSSRTREE *__fastcall get_ipKilledSafeGlobs(BottomUpInformation *bui);
tagBV *__fastcall BvAllocPbv(unsigned size);
void __fastcall SsrTreePopulateBvSyms(tagSSRTREE *tree, tagBV *bv);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFree(tagBV *bv);
tagPAS *__fastcall AddToPas(tagPAS *pas, tagSYM *sym, int flag);

struct CallFeSym {
    char pad_0[0x34];
    unsigned char kind;                 // +0x34
    char pad_35[6];
    unsigned flags;                     // +0x3b
    char pad_3f[0x19];
    BottomUpInformation *bui;           // +0x58
};
struct tagASMINFO {
    char pad_0[4];
    tagPAS *pas;                        // +4
    char pad_8[0x14];
    unsigned flags;                     // +0x1c
};
struct SymLink {
    SymLink *next;
    tagSYM *sym;
};
struct ThreadState {
    char pad_0[0xec34];
    SymLink *list;
};

// @ 0x101c9f90 open other: the original allocates the bit vector with push 8/pop ecx and keeps the tree in ecx across calls; this build uses a direct argument and a different list cursor
void __fastcall AdjustAsmInfoForCall(Tuple *t, tagASMINFO *info)
{
    if (!CGNodes)
        return;
    ThreadState *ts = (ThreadState *)tls_0;
    if (*(int *)((char *)ts + 0xdd00))
        return;
    tagSYMBOL *fe = GetCallFeSym(t);
    if (!fe)
        return;
    CallFeSym *sym = (CallFeSym *)fe;
    if (sym->kind != 4)
        return;
    if (!((sym->flags >> 15) & 1))
        return;
    BottomUpInformation *bui = sym->bui;
    if (!get_ipSafeGlobalNotKilled(bui))
        return;
    tagSSRTREE *tree = get_ipKilledSafeGlobs(bui);
    if (!tree) {
        info->flags |= 1;
        return;
    }
    tagBV *bv = BvAllocPbv(8);
    *(unsigned char *)((char *)bv + 4) = 8;
    SsrTreePopulateBvSyms(get_ipKilledSafeGlobs(bui), bv);
    for (SymLink *l = ts->list; l; l = l->next) {
        if (SbvTestBit(bv, (unsigned long)*(unsigned *)((char *)l->sym + 0x28)))
            info->pas = AddToPas(info->pas, l->sym, 0);
    }
    SbvFree(bv);
    info->flags |= 1;
}
