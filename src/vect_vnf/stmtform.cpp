// Initialisation of the statement form of a function's vectorisable loops.
#include "vect.h"
#include "vnf.h"

int  __fastcall sub_1010b900(void *graph, void *sym, int n);              // FgNumberBlocksHelper
void __fastcall sub_100867a0(tagFUNC *func);                              // SsaSetContainingBlocks
bool __fastcall sub_10177600(Tuple *t);                                   // VNF_IsAllowableStmtFormIntrinsic
tagBLOCK *__fastcall sub_10106730(tagFUNC *func, tagBLOCK *b, Tuple *t);   // VNF_InsertStmtBlock

// @ 0x101065a0 open regalloc: the original keeps the loop flags in cl/ch/dl and the tuple list in esi; this build spills them differently, so the first difference is in the prologue.
void __fastcall VNF_InitStmtForm(tagFUNC *func)
{
    tagBLOCK *firstBlock = *(tagBLOCK **)((char *)func + 8);
    if (firstBlock) {
    Tuple *head = *(Tuple **)firstBlock;
    Tuple *end = *(Tuple **)((char *)firstBlock + 0x20);
    Tuple *t = *(Tuple **)((char *)head + 0x1c + 4);
    bool sawBlock = false, sawBad = false, sawGood = false;

    while (t != end) {
        Tuple *next = t->next;
        bool allowed = false;
        if ((t->flags & 1) == 0 && t->opcode != 0x529) {
            if (!sawBad && !sawGood) {
                Tuple *after = t->next;
                if (after && after->kind != KIND_BLOCK) {
                    unsigned char kind = t->kind;
                    Tuple *dst = t->dst;
                    if (kind != 0xe && kind != 0xf && kind != 0x12 && kind != 0x14 && kind != 0x11) {
                        if (!dst) {
                            allowed = true;
                        } else {
                            unsigned char dk = dst->kind;
                            unsigned mask = 1u << (dk & 31);
                            if ((mask & 6) && *(int **)((char *)dst + 0x24) &&
                                **(int **)((char *)dst + 0x24)) {
                                allowed = true;
                            }
                        }
                    }
                }
            }
        }
        if (!sub_10177600(t)) {
            sub_10106730(func, (tagBLOCK *)firstBlock, t);
            sawBad = sawGood = false;
        } else if (allowed) {
            sawBlock = true;
            sawBad = sawGood = false;
        } else if (sawBlock) {
            sub_10106730(func, (tagBLOCK *)firstBlock, t);
            sawBlock = sawGood = true;
        } else {
            sub_10106730(func, (tagBLOCK *)firstBlock, t);
            sawBad = true;
        }
        t = next;
    }
    }
    sub_1010b900(*(void **)func, *(void **)((char *)func + 8), 1);
    sub_100867a0(func);
}
