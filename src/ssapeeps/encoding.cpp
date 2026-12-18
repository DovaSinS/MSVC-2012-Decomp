// @ 0x101414a0 forced 0,1,2,6,7,3,4,5
unsigned PpSsaRegEncodingCost(unsigned long reg)
{
    if (reg < 5)
        return 1;
    if (reg <= 0x10 || (reg > 0x77 && (reg <= 0x7f || reg - 0x98 <= 7)))
        return 2;
    return 1;
}
