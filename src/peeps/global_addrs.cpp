// Marking global-address computations and replacing the repeated ones with a data address.
#include "peeps.h"

extern int g_103fa830;

struct GlobalCountNode {
    char pad_0[0xc];
    int field_c;
    char pad_10[0x30];
    int field_40;
    int field_44;
    int field_48;
};
struct GlobalListNode {
    GlobalListNode *next;
    char *end;
    char pad_8[4];
    GlobalCountNode first;
};
struct GlobalState {
    char pad_0[0x10];
    GlobalListNode *head;
};
struct GlobalBlock {
    char pad_0[0x1c];
    Tuple *first;
};

// @ 0x100e8410 open regalloc: the original keeps the function pointer in ebx and shares the two instruction walks'
// exits; this build uses different registers and separate exits.
void __fastcall PpOptimizeGlobalAddrs(tagFUNC *func)
{
    GlobalState *state = reinterpret_cast<GlobalState *>(tls_11534);
    GlobalListNode *node = state->head;
    while (node) {
        GlobalListNode *next = node->next;
        for (char *e = (char *)&node->first; e < node->end; e += 0x64) {
            GlobalCountNode *cnt = (GlobalCountNode *)e;
            if (((unsigned char *)e)[8] == 0x10)
                cnt->field_44 = 0;
        }
        node = next;
    }

    int uses = 0;
    GlobalBlock *block = (GlobalBlock *)func->field_8->field_0;
    Tuple *t = block->first;
    for (; t; t = (Tuple *)t->next) {
        if (!(t->flags & 1) || t->opcode != 0x13b)
            continue;
        Tuple *src = (Tuple *)t->src;
        if (src->kind != 3)
            continue;
        tagSYM *sym = (tagSYM *)src->sym;
        tagSYM *s = sym->field_c;
        if (s && s->field_4 == ImageBaseSsr) {
            if (PpDstUsedInAddr(t)) {
                if (!(sym->field_44 & 2)) {
                    sym->field_44 |= 2;
                    if (sym->field_44 & 1)
                        uses--;
                }
            } else {
                if (!(sym->field_44 & 1)) {
                    sym->field_44 |= 1;
                    if (sym->field_44 & 2)
                        uses++;
                }
            }
        }
    }
    if (uses >= 2)
        return;

    Tuple *dataaddr = (Tuple *)MakeDataAddr(0x4fd, (tagSYM *)SymMakeUserVar((tagSYMBOL *)ImageBaseSsr));
    t = block->first;
    for (; t; t = (Tuple *)t->next) {
        if (!(t->flags & 1) || t->opcode != 0x13b)
            continue;
        Tuple *src = (Tuple *)t->src;
        if (src->kind != 3)
            continue;
        tagSYM *sym = (tagSYM *)src->sym;
        if (!sym || !sym->field_c || sym->field_c->field_4 != ImageBaseSsr)
            continue;
        if (sym->field_44 & 2)
            continue;
        if (!PpDstUsedInAddr(t))
            continue;

        Tuple *reg = (Tuple *)LoMakeTmpVarReg(*(TupleType *)&g_103fa830);
        Tuple *un = (Tuple *)MakeUnary(0x13b, *(TupleType *)&g_103fa830, dataaddr, reg, Tuple::InsertBefore, t);
        unsigned long op = MapOpcode(0x114);
        t->opcode = (int)op;
        Tuple *ea = (Tuple *)MakeEa(0x4fe, *(TupleType *)&g_103fa830, 0, 0, 0, 0);
        ReplaceSrc(t, src, ea, 0);
    }
}
