// build: /Ob1
#pragma pack(push, 1)
struct DescriptorRecord {
    int kind;
    DescriptorRecord *next;
    int field_8;
    unsigned short field_c;
    char *name;
};

struct tagSYMBOL {
    char field_0[0x37];
    DescriptorRecord *records;
};
#pragma pack(pop)

namespace InterProceduralExceptionOptimization {

// @ 0x1013a4d0 exact
char *GetTypeDescriptorName(tagSYMBOL *descriptor)
{
    DescriptorRecord *record = descriptor->records;
    do {
        record = record->next;
    } while (record->kind != 1 || record->field_8 != 6);
    return record->name;
}

// @ 0x1013a3a0 forced 0,3,4,1,2
bool TypeDescriptorIsEllipsis(tagSYMBOL *descriptor)
{
    return !descriptor || !*GetTypeDescriptorName(descriptor);
}

}
