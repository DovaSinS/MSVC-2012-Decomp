struct TypeList;
struct tagRICHTYPE {
    char field_0[0x18];
    TypeList *fields;
};
struct TypeList {
    tagRICHTYPE *type;
    TypeList *next;
};
char *getmem(unsigned pool, unsigned size);
namespace TypeSystem {
class LookupContext {
    void AppendField(tagRICHTYPE *type, tagRICHTYPE *item);
};

// Adds a field behind the others of a type.
// @ 0x1012f240 forced 0,1,3,2,4,6,5
void LookupContext::AppendField(tagRICHTYPE *type, tagRICHTYPE *item)
{
    TypeList *entry = (TypeList *)getmem(0x22, sizeof(TypeList));
    entry->type = item;
    entry->next = 0;
    TypeList *last = type->fields;
    if (last) {
        while (last->next)
            last = last->next;
        last->next = entry;
    } else {
        type->fields = entry;
    }
}
}
