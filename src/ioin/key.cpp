struct tagILMAP { char *cur; };
inline char cread(tagILMAP *map) { return *map->cur++; }

// The high bit of the second byte announces another sixteen bits.
// @ 0x10123340 forced 0,2,3,1
unsigned long keyread(tagILMAP *map)
{
    unsigned long low = 0, high = 0;
    char *bytes = (char *)&low;
    bytes[0] = cread(map);
    bytes[1] = cread(map);
    if (bytes[1] < 0) {
        bytes[1] &= 0x7f;
        ((char *)&high)[2] = cread(map);
        ((char *)&high)[3] = cread(map);
        low |= high >> 1;
    }
    return low;
}
