// Assumptions that need no evaluation when their operands are known.
// build: ltcg
class Tuple;

__declspec(noinline) unsigned char GoptCheckAssumeExpr(Tuple *t, int flag, int *p);

__declspec(noinline) unsigned char GoptCheckAssumeExpr(Tuple *t, int flag, int *p)
{
    return *p != 0;
}

// @ 0x101aa940 exact
unsigned char GoptCheckAssumeNoevalExpr(Tuple *t, int *p)
{
    return GoptCheckAssumeExpr(t, 0, p);
}
