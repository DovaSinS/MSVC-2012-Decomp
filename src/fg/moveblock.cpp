// Moving a block to follow another block in the flow graph.
struct tagBLOCK;

struct Tuple {
    char pad[4];
    Tuple *next;            // 4
    int opcode;             // 8
    char pad_c[0x18 - 0xc]; // c
    void *field_18;         // 18
    char pad_1c[0x34 - 0x1c]; // 1c
    int field_34;           // 34
    static Tuple *__fastcall FgFindLastTuple(tagBLOCK *);
};

struct tagBLOCK {
    tagBLOCK *next;         // 0
    char pad_4[0x1c - 4];
    Tuple *marker;          // 1c
    Tuple *last;            // 20
    char pad_24[0xac - 0x24];
    void *loop;             // ac
};

struct tagFUNC;
int __fastcall FgBreakFallThrough(tagBLOCK *, tagBLOCK *, tagFUNC *);
int __fastcall LgIsParentLoop(void *, void *);
void __fastcall LgInvertBreak(tagBLOCK *, tagFUNC *);

// @ 0x1004b190 open regalloc: the build keeps oldNext in a stack slot and uses different registers
void __fastcall FgMoveBlock(tagBLOCK *block, tagBLOCK *after, tagFUNC *func)
{
    tagBLOCK *oldNext = block->next;
    if (oldNext == after) {
        if (after)
            after->next = block;
    } else {
        block->next = after;
        Tuple *last = Tuple::FgFindLastTuple(after);
        if (after) {
            Tuple *marker = after->marker;
            after->next = block;
            block->last = marker;
            last->next = marker;
            marker->field_18 = last;
            if (!FgBreakFallThrough(block, oldNext, func)) {
                if (block->loop) {
                    if (!LgIsParentLoop(block->loop, oldNext->loop)) {
                        if (last->field_34 == 0 && last->opcode != 0x54d)
                            LgInvertBreak(block, func);
                    }
                }
            }
        }
    }
}
