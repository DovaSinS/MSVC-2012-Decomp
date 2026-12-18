struct tagILMAP;
struct s_realt {
    char mantissa[8];
    short field_8;
    short exponent;
};
void nread(tagILMAP *map, int n, char *to);

// Reads an 80-bit floating-point constant: the mantissa, then the exponent.
// @ 0x1012cfc0 exact
s_realt rtread(tagILMAP *map)
{
    s_realt value;
    nread(map, 8, value.mantissa);
    nread(map, 2, (char *)&value.exponent);
    return value;
}
