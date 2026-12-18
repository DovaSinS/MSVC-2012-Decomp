// build: /O2
#include "imeta_internal.h"

struct tagASSEMBLYLIST {
    char field_0[12];
    unsigned token;
    tagCILMETASCOPE scope;
    tagASSEMBLYLIST *next;
};

class NoValidation;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagASSEMBLYLIST *, NoValidation> AssemblyList;

// @ 0x1013d360 forced 0,3,1,2,5,7,4,6; speed off
tagCILMETASCOPE *IMetaFindAssemblyByToken(unsigned token)
{
    for (tagASSEMBLYLIST *entry = AssemblyList.value; entry; entry = entry->next)
        if (entry->token == token)
            return &entry->scope;
    return 0;
}
