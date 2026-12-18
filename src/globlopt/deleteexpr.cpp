// Removing an expression from the delete list and its users.
#include "tuple.h"

struct tagSYM {
    char pad[0x60];
    void *field_60;
};
struct tagGOPTLIST;
struct ExprSrc {
    char pad[0x34];
    Tuple *field_34;
};

unsigned char __fastcall LoptAddDeleteList(Tuple *t);
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
int __fastcall LoptHasMoreUses(Tuple *t, Tuple *list);
tagGOPTLIST *__fastcall GoptListRemove(tagGOPTLIST *list, void *t);

// @ 0x1015ec80 open layout: the original's recursion and the LoptHasMoreUses check live in separate cold blocks; the build folds them into the loop. The called functions agree.
void __fastcall LoptDeleteExpression(Tuple *t)
{
    if (t->opcode == 0x510 || !LoptAddDeleteList(t))
        return;
    Tuple *src = t->src;
    Tuple *list = 0;
    if (src->kind == 0xc)
        list = ((ExprSrc *)src)->field_34;
    Tuple *d = t->dst;
    while (d) {
        tagSYM *sym = (tagSYM *)d->sym;
        sym->field_60 = GoptListRemove((tagGOPTLIST *)sym->field_60, t);
        if (!list) {
            while (d) {
                if (LoptIsInductionVariable(d))
                    break;
                d = d->next;
            }
            break;
        }
        if (!Tuple::CmpLeafs(d, list)) {
            if (LoptHasMoreUses(d, list))
                break;
            LoptDeleteExpression(src);
            break;
        }
        d = d->next;
        if (!d)
            return;
        if (LoptIsInductionVariable(d))
            continue;
    }
}
