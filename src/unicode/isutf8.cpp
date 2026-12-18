// 1 when the string has a byte outside ASCII.
// @ 0x101009a0 forced 0,1,4,5,2,3,7,8,6
int UncStrIsUTF8(const char *s)
{
    if (s)
        for (; *s; s++)
            if ((unsigned char)*s >= 0x80)
                return 1;
    return 0;
}
