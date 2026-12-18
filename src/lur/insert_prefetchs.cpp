#include "lur.h"

extern int NoPrefetch;

struct PrefetchTls {
    char pad[0xdd08];
    int field_dd08;                                // 0xdd08
    char pad2[0x1034];
    int field_ed3c;                                // 0xed3c
    char pad3[0x2c];
    int field_ed68;                                // 0xed68
    int field_ed6c;                                // 0xed6c
    char pad4[0x19d0];
    int field_1073c;                               // 0x1073c
    char pad5[0x1cb8];
    int field_123f4;                               // 0x123f4
};
extern __declspec(thread) PrefetchTls tls_0;

void __fastcall LurInsertPrefetchsForPointers(tagLOOP *l, __int64 a, __int64 b, int flag);

// @ 0x10088650 open layout: the prefetch guards are profile-cold and moved to the far block in the original; the build
// keeps them inline and computes the 64-bit multiply with allmul in a different place.
void __fastcall LurInsertPrefetchs(tagLOOP *l, __int64 a, __int64 b, __int64 c)
{
    PrefetchTls *tl = &tls_0;
    if (tl->field_123f4 != 0 || tl->field_dd08 == 0 || NoPrefetch != 0 || (l->flags_4c & 0x10) != 0)
        return;
    if ((__int64)a != 0 || (__int64)b != 0) {
        if (tl->field_1073c == 2)
            return;
        if ((l->flags_4c & 1) != 0)
            return;
        if (l->next) {
            if (b > 0x64 && a >= 0)
                LurInsertPrefetchsForPointers(l, a, b, 0);
            return;
        }
        LurInsertPrefetchsForPointers(l, a, b, 1);
        return;
    }
    if (tl->field_1073c == 2) {
        if (b < 0 || a < 6)
            return;
        if (a * c > tl->field_ed6c)
            return;
        LurInsertPrefetchsForPointers(l, a, b, 0);
        return;
    }
    if (b >= 0 && a >= 0x64)
        LurInsertPrefetchsForPointers(l, a, b, 0);
}
