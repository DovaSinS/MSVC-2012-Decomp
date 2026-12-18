struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x84];
    unsigned char field_8c_0 : 4;
    unsigned char thunkName : 1;
};

// Drops the six-character prefix of a thunk's name, once.
// @ 0x101b1c70 exact
void CiFixThunkName(tagSYMBOL *sym)
{
    if (sym->thunkName) {
        sym->name += 6;
        sym->thunkName = 0;
    }
}
