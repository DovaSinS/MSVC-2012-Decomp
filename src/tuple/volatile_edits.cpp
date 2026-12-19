// build: ltcg /Ob1
#include "operand_lists.h"

extern __declspec(thread) int tls_ec38;

// The caller only takes this path when volatility changes, so the old
// operand alone determines whether to add or remove a volatile PAS.
// @ 0x101a24d0 open 86% other: LTCG folds the TLS base adjustment into the volatility test
Tuple *Tuple::ReplaceSrcVolatile(Tuple *t, Tuple *old, int wasVolatile, Tuple *src, int)
{
    ReplaceSrc(t, old, src);
    if (tls_ec38) {
        if (!wasVolatile)
            AddVolatilePAS(t, 0, AppendDstSymSet);
        else if (!HasVolatile(t))
            RemoveVolatilePASes(t, 0);
    }
    return src;
}

// @ 0x1004d0b0 open 94% other: forcing layout 0,1,3,4,2 and speed off leaves only the linked TLS displacement (0x80 vs 0xec38)
Tuple *Tuple::ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *src)
{
    if (tls_ec38) {
        int wasVolatile = ReadsVolatile(old);
        int isVolatile = ReadsVolatile(src);
        if (isVolatile ^ wasVolatile)
            return ReplaceSrcVolatile(t, old, wasVolatile, src, isVolatile);
    }
    Tuple *replacement = ReplaceAndUnlinkSrc(t, old, src);
    Free(old);
    return replacement;
}
