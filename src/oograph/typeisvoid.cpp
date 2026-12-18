struct tagOOHASH;
struct tagOONODE {
    char field_0[0x30];
    unsigned char kind;
    char field_31[3];
    unsigned char flags_34;
};
tagOONODE *ooFindType(tagOOHASH *hash, unsigned token);

// 1 for a class the graph knows as void. Type specifications (0x1b) have no node.
// @ 0x1013e870 forced 0,4,5,1,2,3
int ooTypeIsVoid(tagOOHASH *hash, unsigned token)
{
    if ((token & 0xff000000) == 0x1b000000)
        return 0;
    tagOONODE *node = ooFindType(hash, token);
    if ((node->flags_34 & 4) && node->kind == 1)
        return 1;
    return 0;
}
