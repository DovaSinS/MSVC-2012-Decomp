// Aliased-definition rewrite walk.
#include "ssa.h"

// @ 0x10158960 open layout: the cold kind-7 branch is placed after the function in the original
void SsaAliasedRewrite(tagFUNC *func)
{
    unsigned buckets = tls_11494 ? 1 : 0;
    char *list = (char *)getmem(MEMPOOL_18, buckets * 4 + 4);
    (void)list;
    Tuple *t = *(Tuple **)func->graph;
    while (t) {
        Tuple *operand = *(Tuple **)((char *)t + 0x20);
        Tuple *def = operand ? *(Tuple **)((char *)operand + 0x18) : 0;
        while (def) {
            Tuple *p = def;
            while (p) {
                Tuple *next = *(Tuple **)((char *)p + 4);
                if (p->kind == 6) {
                    if (CanEnreg(&p->type) && next) {
                        Tuple *rewritten = SsaRewriteAliasedDef(next, 0);
                        SsaRewriteAliasedUse(p, rewritten, next);
                    }
                    break;
                }
                if (((unsigned)p->field_14 & 3) != 0) {
                    if (!next)
                        break;
                    if (next->kind == 6) {
                        if (CanEnreg(&next->type)) {
                            Tuple *rewritten = SsaRewriteAliasedDef(next, 0);
                            SsaRewriteAliasedUse(p, rewritten, next);
                        }
                        break;
                    }
                    p = next;
                    continue;
                }
                p = next;
            }
            def = *(Tuple **)((char *)def + 0x18);
        }
        t = *(Tuple **)((char *)t + 0x18);
    }
}
