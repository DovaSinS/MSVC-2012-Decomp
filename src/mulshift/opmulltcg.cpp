// build: ltcg
// Converts a multiply tuple into a shift-and-add sequence when one operand is constant.
class Tuple {
public:
    int pad_00;
    Tuple *next;        // 0x04
    int pad_08;
    unsigned char kind; // 0x0c
    char pad_0d[0x23];
    Tuple *srcs;        // 0x30

    static void __fastcall SwapSrcs(Tuple *t);
};

int __fastcall MsIntConsiderMul(Tuple *t);
int __fastcall MsGenMulShift(Tuple *t);

// The real one exchanges the first two operands; the whole-program link sees that it leaves ecx (the tuple) alone.
__declspec(noinline) void __fastcall Tuple::SwapSrcs(Tuple *t)
{
    Tuple *first = t->srcs;
    t->srcs = first->next;
    first->next = t->srcs->next;
    t->srcs->next = first;
}

// @ 0x1004da60 forced 0,1,2,3,7,8,4,5,6
int __fastcall MsOpmul(Tuple *t)
{
    int res = 0x7fffffff;
    if (MsIntConsiderMul(t)) {
        Tuple *s1 = t->srcs;
        Tuple *s2 = s1->next;
        unsigned char k2 = s2->kind;
        if (k2 == 7 && s1->kind != 7) {
            res = MsGenMulShift(t);
        } else if (s1->kind == 7 && k2 != 7) {
            Tuple::SwapSrcs(t);
            res = MsGenMulShift(t);
        }
    }
    return res;
}
