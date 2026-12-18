// Halves an even number until it is odd and counts the steps.
// @ 0x10195b40 exact
__int64 MsMakeOdd(__int64 n, __int64 *shift)
{
    __int64 count = 0;
    do {
        n /= 2;
        count++;
    } while (!(n & 1));
    *shift = count;
    return n;
}
