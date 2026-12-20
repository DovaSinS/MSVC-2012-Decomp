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
void RdrMatchIntrinsic(tagILTREE *t, tagRICHTYPE *&type, long &offset);
void RdrMatchExtractOrField(tagILTREE *t, tagRICHTYPE *&type, long &offset);

// Finds the type and offset behind the function pointer of a virtual call.
// @ 0x10134f70 forced 0,1,2,3,5,6,9,7,8,4~
void RdrFindDevirtualizationParamsFromExtract(tagILTREE *t, tagRICHTYPE *&type, long &offset)
{
    tagILTREE *left = t->left;
    switch (left->op) {
    case 0x27:
    case 0x30:
        RdrMatchExtractOrField(t, type, offset);
        break;
    case 0x40:
        RdrMatchIntrinsic(left, type, offset);
        break;
    case 0xb9:
    case 0xbd:
        type = RdrGetStaticType(t);
        if (type)
            offset = 0;
        break;
    }
}
