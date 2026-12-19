struct tagRICHTYPE {
    int field_0;
    union { unsigned char kind; unsigned kindWord; };
    char field_8[8];
    tagRICHTYPE *pointee;
    tagRICHTYPE *modified;
};
namespace TypeSystem {
int IsPointerToVoid(tagRICHTYPE *type);

// 1 for a pointer to a pointer to void, with any modifiers in between.
// @ 0x101a0e90 forced 0,1,2,4,5,7,8,3,6
int IsPointerToPointerToVoid(tagRICHTYPE *type)
{
    if (type->kind == 7) {
        type = type->pointee;
        if (type) {
            while (type->kind == 5)
                type = type->modified;
            if (IsPointerToVoid(type))
                return 1;
        }
    }
    return 0;
}
}
