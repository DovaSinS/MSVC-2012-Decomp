// Zero-trip test inserted before a vectorised loop.
#include "vect.h"

extern __declspec(thread) int tls_1073c;
extern const unsigned char TupCCInverse[];

struct tagSYMBOL;
typedef void (__fastcall *InsCB)(Tuple *, Tuple *);

Tuple *__fastcall sub_100dacf0(Tuple *, int);                            // Tuple::Copy
Tuple *__fastcall sub_10164450(Tuple *, unsigned long, Tuple *);         // VNF_ConvertSrc
Tuple *__fastcall sub_10093630(unsigned long, unsigned long, Tuple *, Tuple *, Tuple *, InsCB, Tuple *); // MakeBinary
Tuple *__fastcall sub_10111740(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, InsCB, Tuple *); // MakeBranch
void __fastcall sub_1004d700(Tuple *, Tuple *);                          // VNF_CopyDebugTagsAndRegion
void __fastcall sub_10111510(Tuple *, Tuple *);                          // Tuple::InsertBefore
tagSYMBOL *__fastcall sub_101231f0();                                    // newlabel
Tuple *__fastcall sub_10113930(tagSYMBOL *);                             // Tuple::MakeLabel
void __fastcall sub_100db600(Tuple *, Tuple *);                          // Tuple::InsertAfter

// The record behind the loop tuple's field_3c.
struct ZeroInfo {
    char field_0[4];
    Tuple *field_4;
    char field_8[0x14];
    Tuple *stride;
    char field_20[0x14];
    int level;
    char field_38;
    unsigned char field_39;
    char field_3a[2];
    unsigned long field_3c;
    Tuple *field_40;
    char field_44[0x34];
    Tuple *field_78;
    char field_7c[0x3c];
    int field_b8;
};

// @ 0x10163c40 open regalloc: the original keeps p1 in esi and p2 in edi; this build assigns the opposite registers, and the first difference is at +6.
void __fastcall VNF_InsertZeroTripTest(Tuple *p1, Tuple *p2, Tuple *a3, Tuple *a4, Tuple *a5, Tuple *a6)
{
    Tuple *target = p2->next;
    if (target->kind != KIND_LABEL) {
        ZeroInfo *vi = *(ZeroInfo **)&p1->field_3c;
        if (target->kind != 0x11 || target->field_3c != 0 || target->opcode == 0x54d)
            target = vi->field_4;
        else if ((unsigned)target->opcode <= 0x5bb) {
            char *q = *(char **)((char *)target + 0x30);
            q = *(char **)(q + 0x24);
            target = *(Tuple **)(q + 0x37);
        }
        else if ((unsigned)target->opcode < 0x71d && target->opcode != 0x627 && target->opcode != 0x63f &&
                 target->opcode != 0x6ae && target->opcode != 0x6af) {
            Tuple *label = sub_10113930(sub_101231f0());
            label->field_28 = p2->field_28;
            sub_100db600(p2, label);
            target = label;
        }
    }
    ZeroInfo *info = *(ZeroInfo **)&p1->field_3c;
    Tuple *r1 = sub_10164450(sub_100dacf0(a3, 0), (unsigned long)a6, info->field_40);
    Tuple *r2 = a4 ? sub_10164450(a4, (unsigned long)a6, info->field_40)
                   : sub_100dacf0(info->field_4, 0);
    Tuple *bin = sub_10093630(0x53d, info->field_3c, a5, r1, r2, sub_10111510, a6);
    *(Tuple **)((char *)a5->field_24 + 0x18) = bin;
    sub_1004d700(bin, info->field_78);
    *(Tuple **)((char *)bin->dst + 0x18) = bin;
    Tuple *br = sub_10111740(0x546, TupCCInverse[info->field_39], target, bin->dst, bin, sub_10111510, a6);
    *(int *)((char *)*(Tuple **)((char *)*(char **)((char *)br + 0x30) + 4) + 0x1c) |= 0x4000;
    sub_1004d700(br, info->field_78);
    if (tls_1073c == 2)
        br->field_28 = info->field_b8;
}
