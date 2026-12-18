// Whether an instruction needs its leaf PAS index merged.
#include "internal.h"

struct IntrInfo {
    unsigned flags;                         // 0x200000: leaf-PAS merge, 2: the other table
    char pad[0x14];
};
extern IntrInfo Intrin_attrs[];
extern IntrInfo g_102e767c[];
extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_ecd0;

// @ 0x100deac0 open regalloc: the original keeps the tuple kind in bl across the TLS access (push ebx; mov bl,[ecx+0xc]) and forms the TLS base with `add eax,8`; this build keeps the kind in al and reaches the same TLS word directly. The intrinsic-attribute merge matches exactly.
int __fastcall ItfInstrNeedLeafPasIndexMerging(Tuple *t)
{
    unsigned char kind = t->kind;
    int result = 0;
    if (kind == 0xe) {
        if (!tls_ecd0)
            return result;
    }
    if (kind != 0x12) {
        if (kind != 0xe)
            return result;
    }
    unsigned index = t->intrinNum;
    unsigned merge = (Intrin_attrs[index].flags & 0x200000) | (g_102e767c[index].flags & 2);
    if (merge)
        result = 1;
    return result;
}
