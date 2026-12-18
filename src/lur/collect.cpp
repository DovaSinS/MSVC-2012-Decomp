// LurCollectModified: collect the modified tuples of a loop into the loop's list.

#include "lur.h"

char *getmem(unsigned pool, unsigned size);

int __fastcall LurInvariantDst(tagLOOP *loop, Tuple *t);
int __fastcall LurTupInModifiedList(void *head, Tuple *t, int flag);

struct ModNode {
    tagBLOCK *block;
    Tuple *copy;
};
struct ModLur { char pad_0[0x5c]; void *modified; };
struct SymWithDefChain { char pad_0[0x18]; void *field_18; };

// layout: the whole walk and the copy-into-a-new-node step are present, but the profiled compiler placed the
// invariant/modified tests in a different order and kept the node's block/copy fields in different registers; the
// build also differs in the first two instructions of the prologue.
// @ 0x10049c70 open layout: the profiled compiler reordered the invariant tests and the prologue differs
void __fastcall LurCollectModified(tagLOOP *loop)
{
    ModNode *head = 0;
    for (tagBLOCK *b = loop->header; b != *(tagBLOCK **)loop->latch; b = *(tagBLOCK **)b) {
        Tuple *t = b->field_1c;
        while (t != b->field_20) {
            if ((t->flags & TUPLE_IS_INSTR) && t->dst) {
                for (Tuple *s = t->dst; s; s = s->next) {
                    if (((1u << s->kind) & 6) == 0 || s->sym == 0)
                        continue;
                    if (((SymWithDefChain *)s->sym)->field_18 == 0)
                        continue;
                    if (LurInvariantDst(loop, s) || LurTupInModifiedList(head, s, 1))
                        continue;
                    ModNode *node = (ModNode *)getmem(0x16, 8);
                    node->copy = Tuple::Copy(s, 0);
                    node->block = b;
                    head = node;
                }
            }
            t = t->next;
        }
    }
    ((ModLur *)loop->lur)->modified = head;
}
