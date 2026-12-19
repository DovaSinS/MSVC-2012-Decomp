// Machine-dependent parameter alignment.
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x1c];
    unsigned long field_1c;
    char pad_20[0x1b];
    unsigned field_3b;
};
#pragma pack(pop)

// @ 0x101173d0 forced 0,2,6,7,8,1/3,4,5
unsigned long __fastcall MdmParamAlignment(tagSYMBOL *sym)
{
    unsigned t = sym->field_3b & 0x1f;
    if (t == 13)
        return sym->field_1c;
    if (t > 16) {
        if (t <= 18)
            return sym->field_1c;
        if ((unsigned)(t - 20) <= 2)
            return 32;
    }
    return 8;
}
