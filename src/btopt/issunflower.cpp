class btopt {
    int BtIsSunflowerOffsetAtFirstArg(unsigned __int64 a, unsigned __int64 b);
    int BtIsSunflower(unsigned __int64 a, unsigned __int64 b);
};

// Tries both orders of the two bit sets.
// @ 0x100425d0 forced 0,1,2,4,3
int btopt::BtIsSunflower(unsigned __int64 a, unsigned __int64 b)
{
    return BtIsSunflowerOffsetAtFirstArg(a, b) || BtIsSunflowerOffsetAtFirstArg(b, a);
}
