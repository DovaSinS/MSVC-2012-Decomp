// globdf.obj: code motion queries on nested loops.

struct tagLOOP {
    tagLOOP *next;                // 0
    tagLOOP *field_4;             // 4
    char pad_8[8];                // 0x8..0xf
    void *field_10;               // 0x10
    char pad_14[8];               // 0x14..0x1b
    void *field_1c;               // 0x1c
};

class Tuple {
public:
    static Tuple *__fastcall FindNextInstrBB(Tuple *t);
};

unsigned char __fastcall GdfQueryCodeMotionInNestedLoops(tagLOOP *loop);

// @ 0x1015d190 open layout: the original inlines the first return-1 block and places the second FindNextInstrBB probe and the loop test at the top in separate cold blocks; ours tail-merges the returns and rotates the loop test to the bottom
unsigned char GdfQueryCodeMotionInNestedLoops(tagLOOP *loop)
{
    if (!loop)
        return 0;
    if (Tuple::FindNextInstrBB((Tuple *)*(void **)((char *)loop->field_10 + 0x1c)))
        return 1;
    if (loop->field_1c) {
        if (Tuple::FindNextInstrBB((Tuple *)*(void **)((char *)loop->field_1c + 0x1c)))
            return 1;
    }
    while (loop) {
        if (GdfQueryCodeMotionInNestedLoops(loop->field_4))
            return 1;
        loop = loop->next;
    }
    return 0;
}
