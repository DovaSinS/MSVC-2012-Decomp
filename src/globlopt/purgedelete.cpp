// Purging the tuples queued for deletion.
#include "tuple.h"

struct tagGOPTLIST;
struct tagSYM {
    char pad[0x18];
    Tuple *field_18;
    char pad2[0x40];
    tagGOPTLIST *field_5c;
    tagGOPTLIST *field_60;
};
Tuple *__fastcall LoptGetDeleteList();
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
tagGOPTLIST *__fastcall GoptListRemove(tagGOPTLIST *list, void *t);
void __fastcall Remove(Tuple *list);

struct DeleteList {
    char pad[4];
    Tuple *field_4;
    char pad2[0x28];
    Tuple *field_30;
    Tuple *field_34;
};

// @ 0x1015ed10 open layout: the original keeps the two deletion queues in separate cold blocks and links a field_18 back pointer in a third; the build merges them.
void __fastcall LoptPurgeDeleteList()
{
    DeleteList *list = (DeleteList *)LoptGetDeleteList();
    if (!list)
        return;

    Tuple *d = list->field_30;
    while (d) {
        if (LoptIsInductionVariable(d)) {
            tagSYM *s = (tagSYM *)d->sym;
            s->field_60 = GoptListRemove(s->field_60, list);
        }
        d = d->next;
    }

    d = list->field_34;
    while (d) {
        if ((1u << d->kind) & 6) {
            tagSYM *s = (tagSYM *)d->sym;
            if (s->field_18) {
                Tuple *r = (Tuple *)list->field_4;
                if (s == r->dst->sym)
                    s->field_18 = (Tuple *)list->field_4;
            } else if (LoptIsInductionVariable(d)) {
                s->field_5c = GoptListRemove(s->field_5c, list);
            }
        }
        d = d->next;
    }

    Remove((Tuple *)list);
}
