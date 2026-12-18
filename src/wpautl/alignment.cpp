#include "paraminfo.h"

// @ 0x101b2cd0 forced 0,1,2,4,3
int WpaCodeGenParamHasKnownMemRefAlign(tagFUNC *func, tagSYMBOL *sym, unsigned char *alignment)
{
    tagWPAPARAMINFO *info = WpaFindMemorizedParamInfo(func, sym);
    if (info && info->alignment) {
        *alignment = info->alignment;
        return 1;
    }
    return 0;
}
