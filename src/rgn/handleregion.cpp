// What the region pass does with one region (rgn.obj).
#include "tuple.h"

enum REGIONKIND { RK_2 = 2, RK_TRY, RK_FINALLY = 5, RK_7 = 7, RK_CATCH };

struct tagREGIONLIST;

struct tagREGION {
    int field_0;
    int kind;
    Tuple *start;
    tagREGIONLIST *children;
    tagREGION *parent;
    char field_14[0xc];
    union { tagREGION *catchParent; void *finallyInfo; };
    int field_24;
    int field_28, field_2c, field_30;
    char field_34[0x10];
    unsigned flags;
    char field_48[0x14];
    unsigned state;
    tagREGION *replacement;
};

void RgnDeadCatch(tagREGION *);
void RgnDeadTry(tagREGION *);

// @ 0x101878b0 forced 0,1,4,2,3; speed off
void RgnDREHandleRegion(tagREGION *region)
{
    if (!region->replacement && !(region->state & 3)) {
        if (region->kind != RK_TRY)
            RgnDeadCatch(region);
        else
            RgnDeadTry(region);
    }
}
