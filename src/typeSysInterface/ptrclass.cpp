struct tagRICHTYPE {
    int field_0;
    unsigned kind : 8;
    unsigned field_5 : 24;
    char field_8[8];
    tagRICHTYPE *pointee;
    tagRICHTYPE *modified;
};
namespace TypeSystem {

// 1 for a pointer to a class or structure, with any modifiers in between.
// @ 0x1018ac90 forced 0,1,2,4,5,6,8,9,7,3
int IsPointerToClassOrStructure(tagRICHTYPE *type)
{
    if (type->kind == 7) {
        tagRICHTYPE *t = type->pointee;
        if (t) {
            while (t->kind == 5)
                t = t->modified;
            if (t->kind == 3 || t->kind == 4)
                return 1;
        }
    }
    return 0;
}
}
