struct tagILMAP;
struct _DOUBLE {
    int lo, hi;
};
void nread(tagILMAP *map, int n, char *to);

// Reads the eight bytes of a floating-point constant.
// @ 0x1012cfa0 exact
_DOUBLE doread(tagILMAP *map)
{
    _DOUBLE value;
    nread(map, 8, (char *)&value);
    return value;
}
