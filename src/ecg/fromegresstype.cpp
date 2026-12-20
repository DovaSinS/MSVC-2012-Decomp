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

// Collects the types that come into the module through a call out of it: the result, and arguments the callee can write.
// @ 0x10053250 forced 0,1,6,2,4,5,7,3~
void ECGGetInvadingTypesFromEgressType(tagRICHTYPE *type, tagBV *types, tagRICHTYPE *(*closure)(tagRICHTYPE *, tagBV *, int))
{
    Argument *a = type->signature->arguments;
    if (type->signature->kind == 1) {
        tagRICHTYPE *result = a->type;
        a = a->next;
        closure(result, types, 1);
    }
    while (a) {
        if (a->kind > 3 || a->kind < 2)
            closure(a->type, types, 0);
        a = a->next;
    }
}
