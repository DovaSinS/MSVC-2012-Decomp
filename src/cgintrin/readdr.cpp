#include "cgintrin.h"

// Read a debug register intrinsic.
// @ 0x1024e0a0 open other: large intrinsic expansion; the build spills ecx/edx in the prologue and sets up the
// helper-call arguments in a different order from the original (sub esp,0x14 vs two pushes).
Tuple *__fastcall CgiReadDR(Tuple *ctx, Tuple **tp)
{
    Tuple *t = *tp;
    int reg = 0x58;
    if (t->kind != 7 || t->field_2c != 0 || (unsigned)t->field_28 >= 8)
        error(0x349);
    Tuple *dst = ctx->dst;
    int index = t->field_28;
    int hi = t->field_2c;
    reg += index;
    if (tls_dcf4 == 0 || g_103f99a4 != 0)
        return dst;
    Tuple *result = dst;
    if (dst && dst->kind == 0xb) {
        TupleType ty = *(TupleType *)&g_103fa5e8;
        Tuple *tmp = sub_100cec10(ty);
        unsigned srcPas = sub_10153c00(ctx);
        unsigned dstPas = sub_10153c20(ctx);
        Tuple *phys = sub_100b0030(*(TupleType *)&reg);
        Tuple *u = sub_100da230(TupleType(0x158), tmp, phys, sub_10111510, ctx);
        sub_100bebc0(u, sub_10047d60(dstPas));
        sub_100bfc70(u, sub_10047d60(srcPas));
        result = u;
    } else if (!dst) {
        TupleType ty = *(TupleType *)&g_103fa5e8;
        Tuple *tmp = sub_100cec10(ty);
        Tuple *phys = sub_100b0030(*(TupleType *)&reg);
        Tuple *u = sub_100da230(TupleType(0x158), tmp, phys, sub_10111510, ctx);
        result = u;
    }
    return result;
}
