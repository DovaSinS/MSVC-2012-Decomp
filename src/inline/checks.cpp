// Checks on the attributes of an inlinee.
#include "fleet/tuple_s012.h"

struct tagFUNC;
struct tagSYMBOL;
struct tagBLOCK;
struct tagSYM;
struct tagCANDIDATES;

int __fastcall InlAllocaRelatedChecks(tagFUNC *, tagSYMBOL *, int, int, int);
extern void __fastcall SymSetAddrTaken(tagSYM *s);

// @ 0x101c9c40 exact
int __fastcall InlCheckInlineeAttribs(tagFUNC *f, tagSYMBOL *s, int a, int b, int c, int d)
{
    if ((d & 0x10) && c != 0)
        return 0;
    return InlAllocaRelatedChecks(f, s, a, b, d) != 0;
}

// @ 0x101c9c70 exact
void __fastcall InlCollectCallRegPres(tagBLOCK *b, Tuple *t, unsigned char mask)
{
    if (t->kind == 0xe)
        *(unsigned short *)&t->field_24 = mask;
}

struct tagCANDIDATES {
    tagCANDIDATES *next;
    void *ptr_4;
    unsigned char field_8[0x11];
    unsigned char field_19;
};

// @ 0x101c9e90 exact
void __fastcall InlMemorizeCandidateRegPres(tagFUNC *f, tagCANDIDATES *c)
{
    while (c) {
        c->field_19 = *(unsigned char *)((char *)c->ptr_4 + 0x24);
        c = c->next;
    }
}

// @ 0x101c9b00 open regalloc: the build uses edi for the outer loop, the original uses edx
void __fastcall FlagAsmAliasedVars(Tuple *list)
{
    for (Tuple *t = list; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        for (Tuple *s = t->src; s; s = s->next) {
            void *sym;
            if (s->kind == 3)
                sym = (void *)s->field_24;
            else {
                unsigned char k = s->kind - 5;
                if (k > 1 || !s->field_2c)
                    continue;
                sym = (void *)s->field_2c;
            }
            void *def = *(void **)((char *)sym + 0xc);
            if (*(int *)((char *)def + 0x10) == 0)
                *(unsigned char *)((char *)sym + 9) |= 2;
            else
                SymSetAddrTaken((tagSYM *)sym);
        }
    }
}

