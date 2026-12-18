// build: /GS
#include "tuple.h"

union tagYMMVALTYPE {
    unsigned char bytes[32];
    unsigned __int64 words[4];
};
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);

// Both stack temporaries leave a word between the vector and the GS cookie.
#pragma pack(push, 4)
struct LocalVector {
    tagYMMVALTYPE value;
    unsigned padding;
};
#pragma pack(pop)

// @ 0x100caad0 open schedule: the build restores edi and esi after the copy instead of in the cookie check
int MscIsVectorZero(tagYMMVALTYPE value, int size)
{
    LocalVector data;
    data.value = value;
    do {
        if (data.value.bytes[--size])
            return 0;
    } while (size > 0);
    return 1;
}

// @ 0x100caa80 forced 0,2,1
int MscIsLoadingZero(Tuple *t)
{
    LocalVector data;
    int size = MscIsFloatOrVectorConstant(t, &data.value);
    if (size)
        size = MscIsVectorZero(data.value, size);
    return size;
}
