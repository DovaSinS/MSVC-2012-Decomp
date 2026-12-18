#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    int field_18;
    char field_1c[0x32];
    int field_4e;
    char field_52[0x15];
    int field_67;
};
#pragma pack(pop)
void coff_closesection(tagSYMBOL *section);

// Closes a section and clears what was written of it, so it can be filled again.
// @ 0x101aef90 exact
void CoffRecreateSection(tagSYMBOL *section)
{
    coff_closesection(section);
    section->field_67 = 0;
    section->field_18 = 0;
    section->field_4e = 0;
}
