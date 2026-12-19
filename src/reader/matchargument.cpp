struct Intrinsic {
    char field_0[0x18];
    unsigned short id;
};
struct tagRICHTYPE;
struct tagILTREE {
    int op;
    int field_4;
    Intrinsic *intrinsic;
    tagILTREE *left;
};
tagRICHTYPE *RdrGetStaticType(tagILTREE *t);

// Finds the type behind the argument of a runtime call: a variable, a constant, or what one intrinsic returns.
// @ 0x101352b0 forced 0,1,8,3,9,4,5,6,7~,2~
void RdrMatchArgument(tagILTREE *t, tagRICHTYPE *&type)
{
    tagILTREE *left = t->left;
    switch (left->op) {
    case 0x30:
        left = left->left;
        if (left->op != 0x27 && left->op != 0xbd && (left->op != 0x40 || left->left->intrinsic->id != 0x73a))
            break;
    case 0xb9:
    case 0xbd:
        type = RdrGetStaticType(t);
    }
}
