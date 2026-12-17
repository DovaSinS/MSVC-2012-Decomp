// Static live-instruction counting and annotation of one data set.
#include "pogo.h"

#pragma pack(push, 1)

struct tagCgPgoInfo {
    char gap[0x18];
    DWORD field_18;
    char gap2[0x34];
    tagPgoHandle *handle_50;
    char gap3[4];
    tagFLOWGRAPH *fg;
    DWORD field_5c;
};

struct tagPgoFuncSym {
    char gap[0xae];
    DWORD flags_ae;
};

struct tagArc {
    tagArc *next;
    char gap[0x1c];
    BYTE field_20;
};

struct tagBlock {
    tagBlock *next;
    char gap[0x8];
    tagArc *arcs;
    char gap2[0x14];
    tagPgoHandle *ptr_24;
    char gap3[0xc];
    DWORD field_30;
    DWORD field_34;
    char gap4[0x80];
    BYTE field_bc;
    char gap5[0x13];
    LONGLONG count_d0;
};

struct tagFg {
    tagBlock *blocks;
};

// @ 0x10218630 open
// regalloc: the original keeps ds in edi, cg/fg in ebx and the handle in esi across calls; this source
// makes the compiler put ds in ebx, the handle in edi and fg in esi and spill cg, so the prologue and
// the call sequences differ even though every field offset and called address is right.
void __fastcall PogoPrepComputeStaticLiveInstDS(tagCALLGRAPHNODE *cg, tagPOGODATASET *ds)
{
    tagPOGODATASET *d = ds;
    if (d->field_30 == -1) {
        DWORD both = d->field_10 | d->field_14;
        if (!both) {
            d->field_30 &= both;
            return;
        }
        if ((((tagPgoFuncSym *)cg->sym)->flags_ae & 0x60) == 0x20) {
            d->field_30 = ((tagCgPgoInfo *)cg->pgo)->field_5c;
            return;
        }
        DWORD saved = tls_108b4;
        tagCgPgoInfo *pgo = (tagCgPgoInfo *)cg->pgo;
        tagPgoHandle *handle = pgo->handle_50;
        tls_108b4 = 0;
        PogoDbOpenFunction(handle);
        tagFg *fg = (tagFg *)pgo->fg;
        tls_dd24 = (DWORD)cg->sym;
        sub_1010b900(fg, cg->sym, 1);
        sub_1020d6d0(fg, cg->sym);
        tls_107c0->field_24 = handle->field_a;
        tls_107c0->field_28 = handle->field_e;
        tls_10814 = handle;
        memset(tls_107c0->ptr_18, 0, tls_107c0->field_34 * 4);
        int base = d->field_38 ? d->field_38 - g_103fa258 : 0;
        g_103fa254 = base;
        sub_10219640(cg, fg);
        g_103fa254 = 0;
        for (tagBlock *b = fg->blocks; b; b = b->next) {
            b->field_bc = 0;
            for (tagArc *a = b->arcs; a; a = a->next)
                a->field_20 = 0;
        }
        sub_102043e0(0, &fg->blocks->count_d0);
        fg->blocks->field_bc = 1;
        sub_10219600(fg);
        sub_10217eb0(fg);
        PogoDbCloseFunction();
        d->field_30 &= 0;
        for (tagBlock *b = fg->blocks; b; b = b->next) {
            if (b->count_d0) {
                struct tagWordAt0 { WORD w; } *h = (tagWordAt0 *)b->ptr_24;
                d->field_30 += h->w;
            }
        }
        tls_108b4 = saved;
        tls_dd24 = 0;
    }
// Static live-instruction analysis of a call-graph node and its data set.
struct tagPOGODATASET {
    char field_0[0x30];
    int field_30;
};

struct PGDInfo {
    char field_0[0x10];
    tagPOGODATASET *ds;
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    PGDInfo *pgd;
    char pad[0x39];
    int field_db;
};
#pragma pack(pop)

void __fastcall PogoPrepComputeStaticLiveInstDS(tagCALLGRAPHNODE *node, tagPOGODATASET *ds);

// @ 0x10218600 exact
void __fastcall PogoPrepComputeStaticLiveInstCG(tagCALLGRAPHNODE *node)
{
    PogoPrepComputeStaticLiveInstDS(node, node->pgd->ds);
    node->field_db = node->pgd->ds->field_30;
}
