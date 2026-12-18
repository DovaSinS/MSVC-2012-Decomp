// build: /GS
// Runtime checks for the /RTC runtime library.
#include "fleet/tuple_s087.h"

struct tagSYMBOL;
tagSYMBOL *__fastcall libentry(const char *, int, unsigned long);
extern char g_1003efc8[];

// @ 0x10251080 open schedule: the original puts the first digit's add after the string copy and the zero stores in edx
Tuple *__fastcall RtcMDGetOverflowFnName(Tuple *t)
{
    char name[28];
    char *p = name + 4;
    unsigned char c1 = (unsigned char)t->src->type.bits;
    for (int i = 0; i < 18; i++)
        p[i] = g_1003efc8[i];
    p[11] = c1 + '0';
    p[16] = '0' + (char)t->type.bits;
    *(unsigned short *)(p + 18) = 0;
    p[20] = 0;
    return Tuple::MakeCodeAddr(0x505, libentry(p, 0, 0));
}
