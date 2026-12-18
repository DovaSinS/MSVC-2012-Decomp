// Recognise a managed-object field access and return where the field lives.
#include "internal.h"

struct tagMOD;
int __fastcall MscCorObjectAccessIntrin(unsigned short opcode);
tagMOD *__fastcall IMetaGetClassFromMember(void *scope);

// Records of the managed-object access chain, named by the offsets this function reads.
#pragma pack(push, 1)
struct MemberDesc {
    int field_0;
    int field_4;
    int field_8;
    char pad_c[0x14];
    unsigned field_20;                  // bit 0x200000: the field has a layout
    char pad_24[0x10];
    unsigned char field_34;             // 1: a field
    char pad_35[0x18];
    int field_4d;                       // unaligned
};
#pragma pack(pop)
struct ArgList {
    int field_0, field_4, field_8;
    int field_c;
};
struct ArgInfo {
    int field_0;
    MemberDesc *field_4;
    int field_8;
    ArgList *field_c;
};
struct ArgNode {
    char pad[0xc];
    unsigned char kind;
    char pad_d[0x17];
    ArgInfo *field_24;
};
struct ChainC { char pad[0x30]; ArgNode *field_30; };
struct ChainB { char pad[0x18]; ChainC *field_18; };
struct ChainA { char pad[0x24]; ChainB *field_24; };
struct ChainRoot { int field_0; ChainA *field_4; };

// @ 0x1013c400 open regalloc: the original keeps the chain pointer in ecx and tests kind 3 then 2 in a cold block; this build uses edx and an inline je/cmp, 3 bytes larger
int __fastcall ItfManagedParseObjectField(Tuple *t, int *a, int *b, tagMOD **c)
{
    if (MscCorObjectAccessIntrin(t->field_48)) {
        ChainRoot *root = (ChainRoot *)t->src;
        ArgNode *node = root->field_4->field_24->field_18->field_30;
        unsigned char kind = node->kind;
        if (kind == 3 || kind == 2) {
            ArgInfo *info = node->field_24;
            if (info->field_c->field_4 != 0) {
                MemberDesc *m = info->field_4;
                if (m->field_34 == 1 && (m->field_20 & 0x200000)) {
                    int field = m->field_4d;
                    *b = field;
                    int cls = m->field_8;
                    *(int *)c = cls;
                    *a = (int)IMetaGetClassFromMember((char *)cls + 0x2f4);
                    return 1;
                }
            }
        }
    }
    return 0;
}
