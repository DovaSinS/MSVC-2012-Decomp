#include "fleet/pogo_s021.h"

// Look up a branch's recorded information in the call-site data.
// @ 0x10204ce0 exact
struct PogoBranchBuckets {
    int field_0[6];
    tagPOGOBRANCHINFO *buckets[1];                       // 0x18
};

tagPOGOBRANCHINFO *__fastcall PogoLookupBranchInfoFromData(tagPOGOCALLSITE *site, unsigned probeId, unsigned a, POGOBRANCHTYPE type)
{
    unsigned short count = *(unsigned short *)((char *)site + 0x34);
    unsigned bucket = probeId % count;
    tagPOGOBRANCHINFO **buckets = *(tagPOGOBRANCHINFO ***)((char *)site + 0x18);
    for (tagPOGOBRANCHINFO *info = buckets[bucket];
         info; info = *(tagPOGOBRANCHINFO **)info) {
        if (*(unsigned short *)((char *)info + 4) == probeId &&
            *(unsigned char *)((char *)info + 0x10) == a &&
            *(int *)((char *)info + 8) == (int)type)
            return info;
    }
    return 0;
}

// Read a call-probe count, falling back to the paired count field.
// @ 0x10204390 open schedule: the build places xor eax,eax after the stores, the original places it before
int __fastcall PogoGetCallInfoCount(tagPROBEINFO *pi, POGOCALLPROBETYPES type, __int64 *out)
{
    unsigned index = pi->field_8 + pi->field_48 * 2 + type;
    if (!PogoGetProfileCount(index, out))
        return 0;
    if (*(unsigned char *)((char *)pi + 0x4a) & 0x10) {
        int lo = *(int *)((char *)pi + 0x40);
        int hi = *(int *)((char *)pi + 0x44);
        if ((lo & hi) != -1) {
            *(int *)out = lo;
            *((int *)out + 1) = hi;
            return 1;
        }
    }
    return 0;
}
