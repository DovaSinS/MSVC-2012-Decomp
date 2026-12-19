struct tagILMAP {
    char *cur;
};

// Copies n bytes out of the IL stream.
// @ 0x1012cff0 exact
void nread(tagILMAP *map, int n, char *to)
{
    for (int i = 0; i < n; i++) {
        char c = *map->cur++;
        *to++ = c;
    }
}
