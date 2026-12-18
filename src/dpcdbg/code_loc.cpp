// Source locations in the generated HLSL bytecode, ordered by segment then offset.
struct HLSLCodeLoc {
    unsigned a, b;
    static int __fastcall Compare(const HLSLCodeLoc &, const HLSLCodeLoc &);
};

// @ 0x1023e150 exact
int __fastcall HLSLCodeLoc::Compare(const HLSLCodeLoc &x, const HLSLCodeLoc &y)
{
    if (x.a == y.a && x.b == y.b) return 0;
    if (x.a > y.a || (x.a == y.a && x.b > y.b)) return 1;
    return -1;
}
