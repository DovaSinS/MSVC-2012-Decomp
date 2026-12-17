struct tagSYM;
int __fastcall sub_10234a20(tagSYM *);

struct tagSYM {
    int field_0, field_4, field_8;
    int field_c;    // 0xc  list head
    int field_10;   // 0x10 next
    int pad14[1];
    int field_18;   // 0x18
    int pad1c[2];
    int field_24;   // 0x24
    int field_28;   // 0x28
    int pad2c[4];
    int field_3c;   // 0x3c
};

struct PointsToAnalysis {
    union AddrOf { int value[2]; };
private:
    static void __fastcall SetAddrOf(tagSYM *, PointsToAnalysis::AddrOf *, PointsToAnalysis::AddrOf);
    void __thiscall InvaidateMBSym(tagSYM *, PointsToAnalysis::AddrOf *);
};

// @ 0x10234740 exact
void __thiscall PointsToAnalysis::InvaidateMBSym(tagSYM *s, PointsToAnalysis::AddrOf *a)
{
    tagSYM *cur = (tagSYM *)s->field_c;
    while (cur) {
        int end = s->field_24 + s->field_28;
        if (cur->field_28 >= s->field_28 && cur->field_24 + cur->field_28 <= end && sub_10234a20(cur)) {
            if (cur->field_18 || cur->field_3c) {
                PointsToAnalysis::AddrOf arg3;
                arg3.value[0] = -1;
                arg3.value[1] = 0;
                SetAddrOf(cur, a, arg3);
            }
        }
        cur = (tagSYM *)cur->field_10;
    }
}
