// Whether an instruction tuple has a volatile source or destination.
#include "internal.h"

struct ConservVol {
    unsigned field_1c;                          // bit 0x100: conservatively volatile
};

int __fastcall HasVolatileSrc(Tuple *t);
int __fastcall HasVolatileDst(Tuple *t);

typedef int (__fastcall *VolFilter)(Tuple *, Tuple *);

// @ 0x100e4d70 open layout: the original tests a->kind and c->kind for 0xb first, then walks a chain of flag tests through HasVolatileSrc and HasVolatileDst; the split profile moves five of those blocks into the cold area at 0x102a63fa. This source has the same decisions but a different block order and a normal-compiler layout.
int __fastcall ItfInterfVolatileFilter(Tuple *a, Tuple *b, Tuple *c, Tuple *d, VolFilter filter)
{
    unsigned mask = 0x100;
    if (a->kind == 0xb) {
        if (((ConservVol *)a)->field_1c & mask) {
            if (c->kind != 0xb && HasVolatileSrc(b))
                return 1;
            return 0;
        }
        if (((ConservVol *)c)->field_1c & mask)
            return 1;
        return HasVolatileDst(d);
    }
    if (c->kind == 0xb) {
        if (((ConservVol *)c)->field_1c & mask)
            return 1;
        if (((ConservVol *)a)->field_1c & mask)
            return 0;
        return HasVolatileDst(d);
    }
    return filter(a, c);
}
