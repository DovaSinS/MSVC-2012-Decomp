// The number of the highest set bit.
// @ 0x1016fe10 exact
__int64 OptLog2(unsigned __int64 n)
{
    int log = 0;
    while ((n >>= 1) != 0)
        log++;
    return log;
}
