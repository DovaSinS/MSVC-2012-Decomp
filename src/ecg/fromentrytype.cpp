struct tagBV;
struct tagRICHTYPE;
struct Argument {
    int kind;
    tagRICHTYPE *type;
    Argument *next;
};
#pragma pack(push, 1)
struct Signature {
    char field_0[9];
    Argument *arguments;
    int kind;
};
#pragma pack(pop)
struct tagRICHTYPE {
    char field_0[0x10];
    Signature *signature;
};

// Collects the types that come into the module through one of its entry points.
// @ 0x10053440 forced 0,1,6,2,4,5,7,3~
void ECGGetInvadingTypesFromEntryType(tagRICHTYPE *type, tagBV *types, tagRICHTYPE *(*closure)(tagRICHTYPE *, tagBV *, int))
{
    Argument *a = type->signature->arguments;
    if (type->signature->kind == 1) {
        tagRICHTYPE *result = a->type;
        a = a->next;
        closure(result, types, 0);
    }
    while (a) {
        if (a->kind > 3 || a->kind < 2)
            closure(a->type, types, 1);
        a = a->next;
    }
}
