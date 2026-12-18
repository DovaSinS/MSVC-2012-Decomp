class btopt {
    char field_0[0x5c];
    int isUnsigned;
    int less(__int64 a, __int64 b);
};

// Compares two range limits, signed or unsigned as the test is.
// @ 0x10043210 layout
int btopt::less(__int64 a, __int64 b)
{
    if (isUnsigned)
        return (unsigned __int64)a < (unsigned __int64)b;
    return a < b;
}
