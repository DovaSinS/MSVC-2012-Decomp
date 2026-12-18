// OpenMP library-helper lookup and call construction.
#include "fleet/omp_s060.h"
#include <intrin.h>

#pragma pack(push, 1)
struct tagOMPHELPER {
    const char *field_0;                     // at OmpHelperArray
    const char *name;                        // at g_1001cc8c
    unsigned char pad8;
    unsigned char is_metadata;               // at g_1001cc91
    unsigned char pad[0xe];
};
#pragma pack(pop)
extern const tagOMPHELPER OmpHelperArray[];

struct tagSYMBOL {
    unsigned char pad[0x20];
    unsigned long flags;                     // at +0x20
};

extern int tls_index;
extern int __tls_index;

tagSYMBOL *__fastcall libentry(const char *name, int len, unsigned long pool);
void __fastcall OmpGetLibHelperMetadata(tagSYMBOL *sym, OMPHELPER_ENUM helper, unsigned long flags, tagCORSIG *sig);

// @ 0x101d9800 open other: the build emits a relocatable __tls_index reference and a different helper-info addressing mode
tagSYMBOL *__fastcall OmpLibHelper(OMPHELPER_ENUM helper, unsigned long flags)
{
    char *base = *(char **)(__readfsdword(0x2c) + __tls_index * 4);
    int configured = *(int *)(base + 0x123f4);
    const tagOMPHELPER *info = &OmpHelperArray[helper];
    const char *name = configured ? info->name : info->field_0;
    tagSYMBOL *sym = libentry(name, 0, 0);
    if (!configured)
        return sym;
    if ((sym->flags & 0x200000) != 0) {
        if (!info->is_metadata)
            return sym;
        sym->flags |= 0x40;
        return sym;
    }
    if (!info->is_metadata)
        OmpGetLibHelperMetadata(sym, helper, 0, 0);
    return sym;
}
