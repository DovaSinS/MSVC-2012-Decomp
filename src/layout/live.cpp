// build: ltcg
// Marking symbols live from instrumentation data.
#include "layout.h"

// The real symlook does not read its mod argument here; keep that fact local so
// the whole-program build may pass only the key.
__declspec(noinline) tagSYMBOL *symlook(unsigned __int64 key, tagMOD *)
{
    return (tagSYMBOL *)key;
}

union tagKEY {
    struct { unsigned lo, hi; } part;
    unsigned __int64 full;
};

// @ 0x10213110 open other: the build passes the 64-bit key on the stack rather than in ecx:edx, and lacks the aligned prolog
void LayoutSetLiveInitData(tagSYMBOL *sym)
{
    tagSRGLINK *l = ((tagINVOC *)sym)->srg;
    while (l) {
        if (l->field_0 == 2) {
            tagKEY k;
            k.part.hi = *(unsigned *)((char *)sym + 8);
            k.part.lo = (unsigned)l->field_8;
            tagSYMBOL *s = symlook(k.full, *(tagMOD **)((char *)sym + 8));
            if (s && *(unsigned char *)((char *)s + 0x34) == 1 && SSMarkIsPogoLive(s) && *(int *)((char *)s + 0x37))
                LayoutSetLiveInitData(s);
        }
        l = l->next;
    }
}
