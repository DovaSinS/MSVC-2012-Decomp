struct TypeList;
struct tagRICHTYPE {
    char field_0[0x10];
    TypeList *bases;
};
struct TypeList {
    tagRICHTYPE *type;
    TypeList *next;
};
char *getmem(unsigned pool, unsigned size);
namespace TypeSystem {
class LookupContext {
    void AppendBaseType(tagRICHTYPE *type, tagRICHTYPE *base);
};

// Adds a base class behind the others of a type.
// @ 0x1012f740 exact
void LookupContext::AppendBaseType(tagRICHTYPE *type, tagRICHTYPE *base)
{
    TypeList *entry = (TypeList *)getmem(0x22, sizeof(TypeList));
    entry->type = base;
    entry->next = 0;
    TypeList *last = type->bases;
    if (last) {
        while (last->next)
            last = last->next;
        last->next = entry;
    } else {
        type->bases = entry;
    }
}
}
