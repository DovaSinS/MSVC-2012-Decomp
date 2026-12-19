// The number of the highest set bit.
// @ 0x1014e190 exact
__int64 log2_64(__int64 n)
{
    __int64 log = 0;
    while ((n >>= 1) != 0)
        log++;
    return log;
}
