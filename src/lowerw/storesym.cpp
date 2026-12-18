// Symbol-store lowering in lowerw.obj.
class Tuple;
struct tagSYM;
extern void *g_103f99c4;
Tuple *__fastcall sub_100ebdf0(int op, Tuple *t, int value);
Tuple *__fastcall sub_10183350(int op, void *cb, int type, void *tail);

class Tuple {
public:
    char pad_0[8];
    int opcode;          // +8
    char pad_c[4];
    int field_10;        // +0x10
    char pad_14[8];
    int flags_1c;        // +0x1c
    char pad_20[4];
    tagSYM *field_24;    // +0x24
};
struct tagSYM {
    char pad_0[8];
    unsigned char kind;  // +8
};

// @ 0x100eb240 open frame: the original has a rare cold block (moved away by the profile) that calls WvmMakeInstr; a whole body cannot be placed byte-exactly without forcing that layout
void __fastcall sub_100eb240(Tuple *t)
{
    int op;
    if (t->opcode == 0x4fc) {
        op = (t->field_24->kind != 5) ? 1 : 0;
        op = ((op - 1) & 0xd) + 0x5ce;
    } else {
        if (t->flags_1c & 0x100)
            sub_10183350(0x6aa, 0, 0, g_103f99c4);
        op = 0x694;
    }
    sub_100ebdf0(op, t, t->field_10);
}
