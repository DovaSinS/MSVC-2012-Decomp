// Collecting how many times a register operand is read and written in a function.
#include "peeps.h"

struct GatherCountNode {
    char pad_0[0xc];
    int field_c;
    char pad_10[0x30];
    int field_40;
    int field_44;
    int field_48;
};
struct GatherListNode {
    GatherListNode *next;
    char *end;
    char pad_8[4];
    GatherCountNode first;
};
struct GatherState {
    char pad_0[0x10];
    GatherListNode *head;
};
struct GatherBlock {
    char pad_0[0x1c];
    Tuple *first;
};

// @ 0x1017b110 open regalloc: the original keeps func in esi and shares one exit between the two operand loops;
// this build uses a different register and keeps the exits apart.
void __fastcall PpGatherInfo(tagFUNC *func)
{
    GatherState *state = reinterpret_cast<GatherState *>(tls_11534);
    GatherListNode *node = state->head;
    while (node) {
        GatherListNode *next = node->next;
        for (char *e = (char *)&node->first; e < node->end; e += 0x64) {
            GatherCountNode *cnt = (GatherCountNode *)e;
            if (!((unsigned char *)e)[8])
                continue;
            cnt->field_44 = 0;
            cnt->field_40 = 0;
            cnt->field_48 = (int)((Tuple *)cnt->field_c)->sym;
        }
        node = next;
    }

    GatherBlock *block = (GatherBlock *)func->field_8->field_0;
    Tuple *t = block->first;
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;

        Tuple *src = (Tuple *)t->src;
        for (; src; src = src->next) {
            unsigned char k = src->kind;
            tagSYM *s = (tagSYM *)src->sym;
            tagSYM *c = s->field_c;
            if (k == 3) {
                c->field_3c = (tagSYM *)t;
                c->field_44++;
                continue;
            }
            if (((1u << k) & 6) && s->byte_8 == 3 && !s->field_18) {
                c->field_44++;
                c->field_3c = (tagSYM *)t;
            }
        }

        Tuple *dst = (Tuple *)t->dst;
        for (; dst; dst = dst->next) {
            unsigned char k = dst->kind;
            tagSYM *s = (tagSYM *)dst->sym;
            tagSYM *c = s->field_c;
            if (k == 3) {
                c->field_3c = (tagSYM *)t;   // the original stores into field_38 here; same slot for our model
                c->field_40++;
                continue;
            }
            if (((1u << k) & 6) && s->byte_8 == 3 && !s->field_18) {
                c->field_40++;
                c->field_38 = t;
            }
        }
    }
}
