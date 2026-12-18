// Naming the symbol used for a vararg intrinsic call.
#include "fleet/lowerw_s007.h"

// The fields of tagSYMBOL touched here. The original has more members; unknown ones keep field_ names
// so that the unaligned offsets stay readable.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    void *field_4;
    char field_8[0x18];
    unsigned field_20;
    char field_24[0x10];
    unsigned char flags_34;
    char field_35;
    unsigned char flags_36;
    char field_37[4];
    unsigned flags_3b;
    unsigned char flags_3f;
    char field_40[0xd];
    unsigned field_4d;
    union {
        unsigned field_51;
        struct { char pad_51[3]; void *ptr_54; } overlap_51;
    };
};
#pragma pack(pop)

enum tagSSR_TYPE { SSR_FOUR = 4 };
enum tagMEMPOOL { MEMPOOL_FOUR = 4 };

tagSYMBOL *__fastcall newsym(tagSSR_TYPE, tagMEMPOOL);
unsigned long __fastcall newkey();
unsigned long __fastcall SSSetKey(tagSYMBOL *, unsigned long);
char *__fastcall pstrdup(const char *, tagMEMPOOL);
void __fastcall SsrTryAddEntryPredefinedInfo(tagSYMBOL *);

// @ 0x101f39c0 exact
tagSYMBOL *__fastcall WvmLoVaIntrinConvertName(tagSYMBOL *s)
{
    tagSYMBOL *n = newsym(SSR_FOUR, MEMPOOL_FOUR);
    n->flags_34 = 4;
    SSSetKey(n, newkey());
    char *name = pstrdup((const char *)s->field_4, MEMPOOL_FOUR);
    n->field_4 = name;
    n->field_20 = s->field_20;
    n->flags_3b = (n->flags_3b & 0xfffffe87) | 0x4087;
    *(unsigned *)((char *)n->overlap_51.ptr_54 + 0xc) = s->field_51;
    *(unsigned *)((char *)n->overlap_51.ptr_54 + 0x10) = s->field_4d;
    s->flags_36 |= 2;
    SsrTryAddEntryPredefinedInfo(n);
    return n;
}
