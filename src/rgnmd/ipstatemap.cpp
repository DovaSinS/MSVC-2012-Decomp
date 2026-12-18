// rgnmd.obj: emit the IP-to-state map for separated code.

class Tuple {
public:
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static Tuple *FindNextInstr(Tuple *t);
};

struct initil {};

struct tagFUNCLOC {
    char pad_0[8];
    __int64 field_8;                                   // +8
};

int __fastcall UWGetTupleOffset(Tuple *t);
tagFUNCLOC *__fastcall UWGetFuncLoc(Tuple *t);
initil **__fastcall InitCreateSymbolicSubrec(initil **rec, void *sym, int off, unsigned, int type);
initil *__fastcall new_init(int type);

// @ 0x102537a0 open other: the original walks a tuple chain, splitting the state map at each function-location change and building a symbolic subrecord; reproducing the exact 236-byte body needs the full initil layout and loop structure.
void __fastcall RgnMdEmitSepCodeIpToStateMap(Tuple *t, Tuple *t2, int *count, initil ***rec, int *rec2)
{
    Tuple *label = Tuple::FindNextLabelOrInstr(t);
    Tuple *instr = Tuple::FindNextInstr(label);
    int state = *(int *)((char *)instr + 0x2c);
    int baseOff = UWGetTupleOffset(instr);
    (void)state;
    (void)baseOff;
    while (t != t2) {
        if (*(unsigned char *)((char *)t + 0xd) & 1) {
            tagFUNCLOC *loc = UWGetFuncLoc(t);
            __int64 val = loc->field_8;
            if (val != *(int *)t2 && val != -2) {
                initil **sub = InitCreateSymbolicSubrec(*rec, 0, (int)(val - baseOff), 4, 0x12);
                initil *n = new_init(1);
                *sub = n;
                ++*count;
            }
        }
        t = (Tuple *)((char *)t + 4);
    }
    *rec2 = 0;
}
