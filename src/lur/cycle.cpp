// LurGatherCycle: mark the tuples of a cycle and recurse into nested cycles.

#include "lur.h"

extern int NoCodeGenPass;

struct GCBlock { char pad_0[0xac]; void *field_ac; };  // 0xac

// The part of a loop symbol's record read by the indirect-base tests.
struct GCIndirSym {
    char pad_0[8];
    unsigned char byte_8;
    unsigned char flags_9;
    unsigned char flags_a;
    char pad_b;
    struct GCIndirInfo *info_c;
    char pad_10[0x44 - 0x10];
    unsigned char flags_44;
};
struct GCIndirInfo { char pad_0[0x10]; int field_10; };

void __fastcall LurPushInstr(Tuple *t);
void __fastcall LurGatherCycle(tagLOOP *loop, Tuple *t);

// layout: the build keeps the cycle mark in memory and omits the recursion's post-call advance, and the profiled compiler moved the NoCodeGenPass and byte_8 dispatch blocks into a cold area; the build also inlines the shared push-and-return tail.
// @ 0x10089ad0 open layout: the profiled compiler moved the NoCodeGenPass and byte_8 blocks to a cold area
void __fastcall LurGatherCycle(tagLOOP *loop, Tuple *t)
{
    if (t->field_24 == 0) {
        t->field_24 = 1;
        LurPushInstr(t);
        t = t->src;
    } else {
        GCBlock *blk = (GCBlock *)t->field_28;
        if (blk && blk->field_ac == loop)
            LurGatherCycle(loop, t->prev);
    }
    while (t) {
        unsigned char kind = t->kind;
        bool push = false;
        if (kind == 1) {
            push = true;
        } else if (kind == 2) {
            GCIndirSym *s = (GCIndirSym *)t->sym;
            if (NoCodeGenPass) {
                if (s->flags_44 & 4)
                    push = true;
            } else if (s->info_c->field_10 != 0) {
                if (!(s->flags_a & 0x80)) {
                    unsigned char b = s->byte_8;
                    if (b == 5 || b == 3 || b == 6)
                        push = true;
                }
            } else {
                unsigned char b = s->byte_8;
                if (b == 4) {
                    if (!(s->flags_9 & 2)) {
                        Tuple *p = t->prev;
                        if (p && p->prev) {
                            Tuple *pp = p->prev;
                            if (pp->kind == KIND_SSA_DEF) {
                                push = false;
                            } else if (pp->kind == KIND_BLOCK) {
                                push = true;
                            } else {
                                pp = pp->prev;
                                push = pp == 0;
                            }
                        }
                    } else if (!(s->flags_a & 0x80)) {
                        push = true;
                    }
                } else if (b == 5 || b == 3 || b == 6) {
                    push = true;
                }
            }
        }
        if (push) {
            LurPushInstr(t);
            return;
        }
        t = t->next;
    }
}
