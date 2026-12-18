struct TypeList;
struct tagRICHTYPE {
    char field_0[0x14];
    TypeList *derived;
};
struct TypeList {
    tagRICHTYPE *type;
    TypeList *next;
};
char *getmem(unsigned pool, unsigned size);
namespace TypeSystem {
class LookupContext {
    void AppendDerivedType(tagRICHTYPE *type, tagRICHTYPE *item);
};

// Adds a derived class behind the others of a type.
// @ 0x1012f780 forced 0,1,3,2,4,6,5
void LookupContext::AppendDerivedType(tagRICHTYPE *type, tagRICHTYPE *item)
{
    TypeList *entry = (TypeList *)getmem(0x22, sizeof(TypeList));
    entry->type = item;
    entry->next = 0;
    TypeList *last = type->derived;
    if (last) {
        while (last->next)
            last = last->next;
        last->next = entry;
    } else {
        type->derived = entry;
    }
}
}
