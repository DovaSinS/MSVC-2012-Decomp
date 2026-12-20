struct tagMOD;
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x28];
    unsigned char kind;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
template <class T> T *MscListNew(int pool, T **freeList);
extern tagMOD *g_103e81b4;
extern tagSYMLIST *g_103e81ac;
extern tagSYMLIST *g_103e81a8;

// Remembers a function or variable of the module being read.
// @ 0x100f45d0 forced 0,1,3,4,2~
void ModAddToSsrList(tagSYMBOL *sym)
{
    if (sym->module == g_103e81b4 && (sym->kind == 4 || sym->kind == 1)) {
        tagSYMLIST *entry = MscListNew(0x11, &g_103e81ac);
        entry->sym = sym;
        entry->next = g_103e81a8;
        g_103e81a8 = entry;
    }
}
