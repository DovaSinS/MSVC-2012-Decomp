// Global rename of a right-hand-side operand and the SSA stack/bitvector lookup.
#include "ssa.h"

// @ 0x1008f070 open layout: the two cold paths are moved to the end of the function in the original
void SsaGoptRenameRval(tagBLOCK *block, Tuple *a, Tuple *b, int n)
{
    if (SsaIgnoreSrcMd(a, b))
        return;
    Tuple *def = b->prev;
    int hash;
    if (!def) {
        int defno = (int)b->field_14 >> 2;
        tagSYM *sym = tls_11488[defno];
        hash = (int)sym;
    } else {
        hash = (int)def->field_14 >> 2;
    }
    tagOPTRENAME *ren = SsaOptTos(hash, b);
    if (!ren) {
        if (!NoCodeGenPass) {
            if (b->kind == 1) {
                SsaOptPushDefRename(b, SSA_CONTEXT_ONE, b, hash, block);
                return;
            }
            if (b->kind == 2) {
                Tuple *operand = (Tuple *)b->field_24;
                if (!(*(int *)((char *)operand + 0xc)))
                    SsaOptPushDefRename(b, SSA_CONTEXT_ONE, b, hash, block);
            }
        }
        return;
    }
    if (ren->state == 3) {
        SsaOptWireRvalUse(a, b, n, block, ren);
        SsaGoptCseWithPhi(block, a, b, ren);
        return;
    }
    if (((unsigned)ren->field_14 & 3) == 2)
        return;
    int defno = (int)ren->field_14 >> 2;
    if (!defno) {
        Tuple *d = (Tuple *)ren->field_8;
        defno = (int)d->field_14 >> 2;
    }
    (void)defno;
}

// @ 0x1005df70 open layout: the cold NoCodeGenPass and memory-operand paths are moved out of line
tagOPTRENAME **SsaObtainStackAndBv(Tuple *t1, Tuple *t2, tagBV **bvOut)
{
    unsigned char kind = t2->kind;
    if (!NoCodeGenPass) {
        if (kind == 1) {
            *bvOut = (tagBV *)tls_11474;
            return (tagOPTRENAME **)tls_11464;
        }
        if (kind == 2) {
            tagSYM *operand = (tagSYM *)t2->field_24;
            if (operand->field_c == 0) {
                unsigned char sub = operand->kind;
                if (sub == 3 && (operand->field_9 & 2) && (operand->field_a & 0x80)) {
                    if (t2->flags & 1) {
                        *bvOut = tls_1147c;
                        return (tagOPTRENAME **)tls_11460;
                    }
                }
                if (sub == 4 || sub == 5 || sub == 6) {
                    *bvOut = tls_11478;
                    return (tagOPTRENAME **)tls_11460;
                }
            }
            if (*(unsigned char *)((char *)operand + 0x44) & 4) {
                *bvOut = tls_11478;
                return (tagOPTRENAME **)tls_11460;
            }
        }
    }
    if (kind == 6) {
        *bvOut = (tagBV *)tls_11468;
        return (tagOPTRENAME **)tls_11460;
    }
    if (kind == 5) {
        *bvOut = (tagBV *)tls_11468;
        return (tagOPTRENAME **)tls_1147c;
    }
    if (t1->flags & 8) {
        *bvOut = tls_11478;
        return (tagOPTRENAME **)tls_11460;
    }
    *bvOut = (tagBV *)tls_11468;
    return (tagOPTRENAME **)tls_11460;
}
