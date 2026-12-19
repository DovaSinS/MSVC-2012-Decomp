struct tagILMAP {
    char *cur;
};

// Skips a type index in the IL stream. Bytes with the top bit set continue it.
// @ 0x10198900 exact
void tiskip(tagILMAP *map)
{
    while (*map->cur++ < 0)
        ;
}
