struct tagILMAP {
    char *cur;
};
inline char cread(tagILMAP *map) { return *map->cur++; }

// Reads a number from the IL: one byte, or 0x80 and then two.
// @ 0x10130090 forced 0,1,3,2
short shread(tagILMAP *map)
{
    short value = 0;
    char c = cread(map);
    if (c != -128)
        return c;
    ((char *)&value)[0] = cread(map);
    ((char *)&value)[1] = cread(map);
    return value;
}
