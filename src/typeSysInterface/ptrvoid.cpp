struct tagRICHTYPE {
    int field_0;
    unsigned char kind;
    char field_5[0xb];
    unsigned long index;
    tagRICHTYPE *modified;
};
namespace TypeSystem {

// 1 for a pointer to void. Such pointers are built in and have a CodeView type index.
// @ 0x101a0ec0 forced 0,2,3,9,10,4,5,6,7,8,1
int IsPointerToVoid(tagRICHTYPE *type)
{
    while (type->kind == 5)
        type = type->modified;
    if (type->kind == 1) {
        unsigned long index = type->index;
        if (index < 0x1000 && !(index & 0xf0) && (index & 0x700) && (index & 0xf) == 3)
            return 1;
    }
    return 0;
}
}
