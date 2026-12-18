#pragma pack(push, 1)
struct tagMOD;
struct Initializer {
    int field_0;
    Initializer *next;
    unsigned long key;
    char field_c[2];
    int value;
};
struct InitList {
    int field_0;
    Initializer *first;
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x2b];
    InitList *init;
};
#pragma pack(pop)
tagSYMBOL *symlook(unsigned long key, tagMOD *module);
namespace InterProceduralExceptionOptimization {
struct CatchableType {
    int properties;
    tagSYMBOL *type;
};

// Reads the fields of a catchable type out of its initializer.
// @ 0x1013a4f0 forced 0,5,6,1,2,3,4,7,8
void GetCatchableTypeFromSymbol(tagSYMBOL *sym, CatchableType *type)
{
    Initializer *item = sym->init->first;
    for (int i = 0; item; i++) {
        if (i == 0)
            type->properties = item->value;
        if (i == 1) {
            type->type = symlook(item->key, sym->module);
            break;
        }
        item = item->next;
    }
}
}
