unsigned __int64 leftShiftOne(unsigned short n);

// A mask with the bits `low` to `high` set. When both are equal, a single bit.
// @ 0x10042670 forced 0,1,3,2
unsigned __int64 bitMasks(int low, int high)
{
    unsigned __int64 mask;
    if (low == high)
        mask = leftShiftOne(low);
    else
        mask = leftShiftOne(high + 1) - leftShiftOne(low);
    return mask;
}
