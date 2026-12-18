#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x43];
    int align;
    char field_47[5];
    unsigned char kind;
    unsigned char flags_4d;
};
#pragma pack(pop)

// Raises the alignment of a section. The first call sets it.
// @ 0x1011cbb0 forced 0,5,7,8,1,2,3,4,6
int SSUpdateAlign(tagSYMBOL *section, int align)
{
    if (section->kind == 0 || section->kind == 0x12 || section->kind == 0x1f || section->kind == 0x1b || section->kind == 0x20)
        if (!(section->flags_4d & 4) || align > section->align) {
            section->align = align;
            section->flags_4d |= 4;
        }
    return section->align;
}
