#include "lur.h"

struct PrevResult { char pad[0x3c]; Tuple *field_3c; };
struct PrevInfo { char pad[4]; int field_4; char pad2[8]; void *field_10; };
struct ExtraLoop {
    char pad[0x38];
    void *field_38;                                // 0x38
    char pad2[4];
    void *field_40;                                // 0x40
    void *field_44;                                // 0x44
    void *field_48;                                // 0x48
    void *field_4c;                                // 0x4c
};

Tuple *__fastcall FindPrev(Tuple *t, unsigned char code);
int __fastcall LurLinearTest(tagLOOP *l, void *out);
int __fastcall CmpLeafs(Tuple *a, void *b);
bool __fastcall LurIVMayOverflow(tagLOOP *l, unsigned char b, void *a, void *c, void *d);

// @ 0x1004a470 open other: the build keeps the loop in esi and the tuple in edi but lets the recursive helper spill the
// flag into a stack slot, where the original keeps it in bh; the early-return blocks are also placed differently.
bool __fastcall LurIVMayOverflow(tagLOOP *l, Tuple *t)
{
    if ((t->field_14 & 0x1f000) == 0x1000)
        return false;
    Tuple *prev = FindPrev(*(Tuple **)((char *)l->latch + 0x20), 0x11);
    bool flag = true;
    PrevResult *pr = (PrevResult *)prev->field_3c;
    if (!pr || ((PrevInfo *)pr)->field_4 != 0)
        return flag;
    int b = *(unsigned char *)((char *)prev + 0xf) & 0x1f;
    void *extra = *(void **)((char *)l + 0x40);
    if (extra) {
        ExtraLoop *e = (ExtraLoop *)extra;
        flag = LurIVMayOverflow(l, (unsigned char)b, e->field_38, e->field_40, e->field_44);
        return flag;
    }
    __int64 linear;
    LurLinearTest(l, &linear);
    extra = *(void **)((char *)l + 0x40);
    if (!extra)
        return flag;
    if (!CmpLeafs(t, *(void **)((char *)extra + 0x48)))
        return false;
    void *p = *(void **)((char *)extra + 0x4c);
    if (!CmpLeafs(t, *(void **)((char *)p + 0x34)))
        return false;
    return flag;
}
