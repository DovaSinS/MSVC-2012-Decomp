enum PARAMETERKIND { PARAMETER_0 };
struct tagRICHTYPE;
struct Argument {
    PARAMETERKIND kind;
    tagRICHTYPE *type;
    Argument *next;
};
#pragma pack(push, 1)
struct Signature {
    char field_0[9];
    Argument *arguments;
};
#pragma pack(pop)
struct tagRICHTYPE {
    char field_0[0x10];
    Signature *signature;
};
char *getmem(unsigned pool, unsigned size);
namespace TypeSystem {
class LookupContext {
public:
    static void AppendParameterToFuncType(tagRICHTYPE *function, tagRICHTYPE *type, PARAMETERKIND kind);
};

// Adds a parameter behind the others of a function type.
// @ 0x101326c0 forced 0,1,2,3,4,6,5
void LookupContext::AppendParameterToFuncType(tagRICHTYPE *function, tagRICHTYPE *type, PARAMETERKIND kind)
{
    Argument *a = (Argument *)getmem(0x22, sizeof(Argument));
    a->kind = kind;
    a->type = type;
    a->next = 0;
    Argument *last = function->signature->arguments;
    if (last) {
        do {
            if (!last->next) {
                last->next = a;
                break;
            }
            last = last->next;
        } while (last);
    } else {
        function->signature->arguments = a;
    }
}
}
