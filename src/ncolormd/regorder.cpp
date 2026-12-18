// The order in which a symbol's register class prefers physical registers.
#include "tuple.h"

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char field_8;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    int field_c;
    unsigned field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
};

extern const unsigned long g_10005ea0[];
extern const unsigned long g_10005ee8[];
extern const unsigned long g_10005f50[];
extern const unsigned long g_10005fb8[];
extern const unsigned long g_10006020[];
extern const unsigned long g_10006080[];
extern const unsigned long g_100060d0[];
extern const unsigned long g_10006150[];
extern const unsigned long g_1001d520[];
extern const unsigned long g_10021bc0[];
extern const unsigned long g_10021c08[];
extern const unsigned long g_10021c50[];
const unsigned long *__fastcall NColMdGetPrefRegOrder(tagSYM *);

// @ 0x1009e410 open layout: the base-type switch has a large cold tail (assert paths and rare classes) that the plain build keeps inline
const unsigned long *__fastcall NColMdGetRegOrder(tagSYM *sym)
{
    unsigned base = ((unsigned)sym->field_0 >> 12) & 0x1f;
    unsigned short low = (unsigned short)sym->field_0 & 0xfff;
    if (base <= 3)
        return base == 0 ? g_10006020 : NColMdGetPrefRegOrder(sym);
    if (base == 0xc)
        return low == 0x10 ? g_10005f50 : g_10006080;
    if (base == 5)
        return low == 4 ? g_10006020 : (low == 8 ? g_100060d0 : g_10006150);
    if (base == 6 || base == 0xd)
        return low == 0x10 ? g_10005fb8 : g_10005ee8;
    if (base == 0xe)
        return g_10021c50;
    if (base == 0xf)
        return g_1001d520;
    if (base > 0xc) {
        if (base == 0x11)
            return g_10021bc0;
        if (base == 0x12)
            return g_10021c08;
    }
    return low == 0x20 ? g_10005ea0 : g_10006150;
}
