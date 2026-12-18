#include "tuple.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned typeFlags;
    char field_3f[5];
    unsigned long typeIndex;
};
#pragma pack(pop)

TupleType p2type(unsigned, unsigned long, unsigned short, unsigned short);

// @ 0x1017f8f0 open other: the original reserves both trailing p2type arguments with push ecx instead of passing explicit zeros
TupleType MscFunctionReturnType(tagSYMBOL *symbol)
{
    return p2type(symbol->typeFlags & 31, symbol->typeIndex, 0, 0);
}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> IsaAvailableSymbol, SecurityCookie;
struct tagSYMTAB;
extern tagSYMTAB Symtab0;
enum tagMEMPOOL { POOL_4 = 4 };
tagSYMBOL *libname(char *, unsigned, long, int);
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short,
                              tagMEMPOOL, int, unsigned long, unsigned char, int, int);

// @ 0x1019ce40 open frame: the build omits the stack word reserved around the libname call
void MscCreateIsaAvailableSymbol()
{
    IsaAvailableSymbol.value = libname("__isa_available", 1, 4, 0);
}

// @ 0x1019ce60 open frame: the original realigns esp to eight bytes before pushing the symbol arguments
void MscCreateGlobalSecurityCookie()
{
    SecurityCookie.value = newnametabwithname("__security_cookie", &Symtab0, 2, 8, 2,
                                               POOL_4, 2, 0, 0, 1, 0);
}
