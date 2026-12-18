// "Two definitions, two uses" predicate, SSA peepholes.
struct tagSYM;

struct tagSYMBOL {
    char pad_0[8];
    unsigned char kind;                             // 0x08
    char pad_9[0x0f];                               // 0x09..0x17
    int field_18;                                   // 0x18
    char pad_1c[0x24];                              // 0x1c..0x3f
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44
};

struct tagSYM {
    char pad_0[0xc];
    tagSYMBOL *sym;                                 // 0x0c
};

class Tuple {
public:
    char pad_0[0xc];
    unsigned char kind;                             // 0x0c
    char pad_d[0x17];                               // 0x0d..0x23
    int field_24;                                   // 0x24
};

// @ 0x101a4c20 open regalloc: the original holds t in esi (push esi/mov esi,ecx) and the return value 1 in edx, and keeps four separate failing blocks; the build holds t in edx and folds the last two checks into sete al (51 vs 59 bytes)
int __fastcall PpIsTwoDTwoU(Tuple *t)
{
    int r = 1;
    if (!((1 << t->kind) & 6))
        return 0;
    tagSYMBOL *s = ((tagSYM *)t->field_24)->sym;
    if (s->kind != 3)
        return 0;
    if (s->field_18 != 0)
        return 0;
    if (s->field_40 != 2)
        return 0;
    if (s->field_44 == 2)
        return r;
    return 0;
}
