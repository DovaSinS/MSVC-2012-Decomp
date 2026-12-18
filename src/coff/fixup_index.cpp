struct FunctionState {
    char field_0[0xe0];
    unsigned long token;
};
extern __declspec(thread) FunctionState *tls_dccc;
struct FunctionInfo {
    char field_0[12];
    unsigned long token;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x24];
    unsigned long index;
    char field_28[12];
    unsigned char subclass;
    char field_35[0x1c];
    union {
        unsigned long token;
        struct {
            char field_51[3];
            FunctionInfo *info;
        } function;
    };
};
#pragma pack(pop)

int coff_isTokenFixup(unsigned short);

// @ 0x100c4020 forced 0,1,7,2,4,6,3/5
unsigned long coff_fixup_helper(tagSYMBOL *sym, unsigned short type, unsigned char useCurrent)
{
    if (!coff_isTokenFixup(type))
        return sym->index;
    if (sym->subclass != 4)
        return sym->token;
    if (useCurrent && tls_dccc->token)
        return tls_dccc->token;
    return sym->function.info->token;
}
