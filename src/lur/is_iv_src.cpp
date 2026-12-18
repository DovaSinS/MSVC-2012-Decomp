#include "lur.h"

enum SR_Action { SR_None = 0, SR_Other = 1 };
struct RegInfo { char pad[8]; char kind; };
struct BlockInfo2 { char pad[0xac]; tagLOOP *owner; };
extern unsigned char RegAttrib[];

int __fastcall LurFindVar(Tuple *t, int n);

// @ 0x1004ab70 open layout: the action switch and the range check live in a cold block in the original; the build keeps
// them in the main path, and the success test is a jump to a shared return rather than a fall-through.
int __fastcall LurIsIvSrc(tagLOOP *l, Tuple *t, Tuple *u, Tuple **arr, int *count, SR_Action action)
{
    int result = 0;
    if (action != 0) {
        switch (action) {
        case 1:  return 0;
        case 2:  return 1;
        case 3:  break;
        default: return 0;
        }
    }
    unsigned int bit = 1u << t->kind;
    if (bit & 0x180) {
        RegInfo *ri = (RegInfo *)t->reg;
        if (!ri || ri->kind != 1)
            return 0;
    }
    if (!(bit & 0x66))
        return 0;
    if (t->kind == 1)
        return 0;
    Tuple *blk = (Tuple *)t->block;
    if (!blk)
        return 0;
    int n = *count;
    if (!LurFindVar(t, n)) {
        if (n >= 0x10)
            return 0;
        arr[n] = blk;
        *count = n + 1;
        result = 1;
    } else {
        result = 1;
    }
    return result;
}
