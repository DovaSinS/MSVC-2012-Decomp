struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags_20;
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;
};
struct tagCALLGRAPHNODELIST {
    tagCALLGRAPHNODELIST *next;
    tagCALLGRAPHNODE *node;
};
extern tagCALLGRAPHNODELIST *g_103e5f40;
extern tagCALLGRAPHNODE *g_103e5f30;
char *getmem(unsigned pool, unsigned size);

// Lists the functions that something outside the module can call.
// @ 0x101360b0 forced 0,4,1,3,2,5
void CgBuildEntryPointList()
{
    g_103e5f40 = 0;
    for (tagCALLGRAPHNODE *n = g_103e5f30; n; n = n->next)
        if (n->symbol->flags_20 & 0x2040) {
            tagCALLGRAPHNODELIST *entry = (tagCALLGRAPHNODELIST *)getmem(8, sizeof(tagCALLGRAPHNODELIST));
            entry->node = n;
            entry->next = g_103e5f40;
            g_103e5f40 = entry;
        }
}
