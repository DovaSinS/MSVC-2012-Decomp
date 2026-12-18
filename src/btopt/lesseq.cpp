class btopt {
    char field_0[0x5c];
    int isUnsigned;
    int lesseq(__int64 a, __int64 b);
};

// Compares two range limits, signed or unsigned as the test is.
// @ 0x100432c0 layout
int btopt::lesseq(__int64 a, __int64 b)
{
    if (isUnsigned)
        return (unsigned __int64)a <= (unsigned __int64)b;
    return a <= b;
}
