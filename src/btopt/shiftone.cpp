// 1 << n, with 0 for n == 64, which a 64-bit shift cannot do.
// @ 0x10043350 exact
unsigned __int64 leftShiftOne(unsigned short n)
{
    return n != 64 ? (unsigned __int64)1 << n : 0;
}
