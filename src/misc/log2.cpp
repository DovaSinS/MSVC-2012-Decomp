// @ 0x1013bd40 exact
long log2(unsigned long value)
{
    long exponent = 0;
    while (value >>= 1)
        ++exponent;
    return exponent;
}
