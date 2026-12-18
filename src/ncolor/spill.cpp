// The spill list.
#include "fleet/ncolor_internal_s003.h"
#include "pool.h"

struct tagSYM {
    unsigned bits;
    char pad[8];
    tagSYM *field_c;                                // 0xc
};

bool EquivType(tagSYM *, tagSYM *);
extern tagSYM *g_103fa314, *g_103fa318, *g_103fa31c;
extern __declspec(thread) void *tls_f660;

struct SpillNode {
    SpillNode *next;                                // 0x0
    tagSYM *sym;                                    // 0x4
    unsigned reg;                                   // 0x8
    unsigned position;                              // 0xc
};

// @ 0x10220ea0 open
void NColAddToPhysregSpillList(tagSYM *sym, unsigned reg, unsigned position)
{
    unsigned limit = 0x10;
    if (!EquivType(sym, g_103fa314) && !EquivType(sym, g_103fa318) && !EquivType(sym, g_103fa31c)) {
        int base = (sym->bits >> 12) & 0x1f;
        switch (base) {
        case 12:
            if ((sym->bits & 0xfff) > limit) break;
        case 13:
            if ((sym->bits & 0xfff) > limit) break;
        case 14:
            if ((sym->bits & 0xfff) > limit) break;
        default:
            break;
        }
    }
    SpillNode *node = (SpillNode *)getmem(8, 16);
    node->sym = sym->field_c;
    node->reg = reg;
    node->position = position;
    node->next = (SpillNode *)tls_f660;
    tls_f660 = node;
}
