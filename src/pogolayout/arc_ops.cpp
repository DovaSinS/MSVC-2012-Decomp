// High-level arc operations.
#include "pogolayout.h"

tagPOGOCOMP *__fastcall PogoLayoutGetComponent(tagCALLGRAPHNODE *node);
void __fastcall PogoLayoutAddComponentArc(tagPOGOCOMP *comp, tagPOGOCOMP *other, __int64 amount);
void __fastcall PogoLayoutSubComponentArc(tagPOGOCOMP *comp, tagPOGOCOMP *other, __int64 amount);

// @ 0x10212090 open frame: the original aligns esp to 8 and keeps the first component at [esp+0xc]; the build does not
void __fastcall PogoLayoutAddArc(tagSYMBOL *from, tagSYMBOL *to, __int64 weight)
{
    int w_lo = *(int *)&weight, w_hi = *((int *)&weight + 1);
    if ((w_lo | w_hi) == 0 || from == to)
        return;
    tagCALLGRAPHNODE *a = from->node, *b = to->node;
    if (a->flags & 1) return;
    if (a->info->field_68 == -1) return;
    if (b->flags & 1) return;
    if (b->info->field_68 == -1) return;
    tagPOGOCOMP *ca = PogoLayoutGetComponent(a);
    tagPOGOCOMP *cb = PogoLayoutGetComponent(b);
    if (w_hi > 0 || (w_hi == 0 && (unsigned)w_lo >= 0)) {
        PogoLayoutAddComponentArc(ca, cb, weight);
    } else {
        __int64 neg = -weight;
        PogoLayoutSubComponentArc(ca, cb, neg);
    }
}
