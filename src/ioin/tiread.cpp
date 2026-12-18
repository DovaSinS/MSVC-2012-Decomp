struct tagILMAP {
    char *cur;
};

// Reads a number from the IL stream, 7 bits a byte, the lowest first.
// @ 0x10133ad0 exact
unsigned long tiread(tagILMAP *map)
{
    unsigned long value = 0;
    int shift = 0;
    unsigned char byte;
    do {
        byte = *map->cur++;
        value |= (byte & 0x7f) << shift;
        shift += 7;
    } while (byte & 0x80);
    return value;
}
