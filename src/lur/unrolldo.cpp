// Unroll a do loop (lur.obj).
#include "lur.h"

struct tagFUNC;

int __fastcall LurCanRemoveEntireLoop(tagLOOP *loop);
int __fastcall LurDivisableFixedTrip(tagLOOP *loop, int trip);
void __fastcall LurCompletelyUnrollLoop(tagLOOP *loop, __int64 count);
int __fastcall LurWorthGeneratingRemLoop(tagLOOP *loop);
void __fastcall LurUnrollModuloDoLoop(tagFUNC *func, tagLOOP *loop, int trip, int flag);
void __fastcall LurUnrollDoFixedAmount(tagLOOP *loop, int trip, int flag);
void __fastcall LurPeelLoop(tagFUNC *func, tagLOOP *loop, int amount);

extern __declspec(thread) int tls_efa4;
extern __declspec(thread) int tls_ef88;
extern __declspec(thread) int tls_efac;
extern __declspec(thread) int tls_efb4;
extern __declspec(thread) int tls_ef84;
extern __declspec(thread) int tls_ef80;
extern __declspec(thread) int tls_ef7c;

struct StateA { char pad_0[0x28]; int field_28; int field_2c; };
struct StateB { char pad_0[0xb]; unsigned char flags_b; };
struct StateC { char pad_0[0x24]; StateB *field_24; };
struct LurInfo {
    int field_0;
    char pad_4[4];
    int field_8;
    char pad_c[4];
    int field_10;
    int field_14;
    char pad_18[0x2c];
    StateA *field_44;
    StateC *field_48;
};

// @ 0x10172c90 open  regalloc: the branches, calls and TLS counters match; c2 keeps lur in esi and the complete-unroll count in edi, the original does the reverse, and the profile moves the peel block to a cold piece
int __fastcall LurUnrollDoLoop(tagLOOP *loop, tagLUR *lur, tagFUNC *func)
{
    LurInfo *info = (LurInfo *)lur;
    StateA *a = info->field_44;
    if (a->field_28 != 1 || a->field_2c != 0) {
        if ((a->field_28 & a->field_2c) != -1) {
            if (!(info->field_48->field_24->flags_b & 0x20))
                info->field_0 = 9;
        }
        return 0;
    }
    if (LurCanRemoveEntireLoop(loop)) {
        info->field_0 = 0xa;
        return 0;
    }
    int trip = info->field_10;
    int complete = info->field_8;
    int div = LurDivisableFixedTrip(loop, trip);
    if (complete && tls_efa4) {
        LurCompletelyUnrollLoop(loop, complete);
        ++tls_ef88;
        return 1;
    }
    if (!tls_efac) {
        info->field_0 = 0xa;
        return 0;
    }
    if (div) {
        LurUnrollDoFixedAmount(loop, trip, 0);
        ++tls_ef80;
        return 0;
    }
    if (info->field_14 > 0) {
        LurPeelLoop(func, loop, info->field_14);
        ++tls_ef7c;
        return 0;
    }
    if (tls_efb4 && LurWorthGeneratingRemLoop(loop)) {
        LurUnrollModuloDoLoop(func, loop, trip, 0);
        ++tls_ef84;
    }
    return 0;
}
