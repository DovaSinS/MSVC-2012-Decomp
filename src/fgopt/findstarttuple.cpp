// Finding the start tuple of a merged region in the fg DAG.
class Tuple;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_1073c;
int __fastcall PogoFgTailMergeCondBranch(Tuple *);

class Tuple {
public:
    char pad0[4];
    Tuple *next;                // +4
    int opcode;                 // +8
    unsigned char kind;         // +0xc
    unsigned char flags;        // +0xd
    char pad_e[0xa];
    Tuple *field_18;            // +0x18
    char pad1c[0x20];
    int field_3c;               // +0x3c
};

static bool IsBranchOpcode(unsigned long op)
{
    if (op == 0x54d)
        return true;
    if (op <= 0x5bb)
        return false;
    return op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

// @ 0x100b8c60 open other: the full body is here, but the profiled loop and the shared return blocks have not been reconstructed byte-exactly
Tuple *__fastcall FgDagFindStartTuple(Tuple *arg1, Tuple *arg2)
{
    Tuple *s = arg1->field_18;
    int i = 0;
    while (i < 30) {
        unsigned char k = s->kind;
        if (k == 0x16)
            return s;
        if (s == arg2 || k == 0x17 || k == 0x19 || k == 0xf)
            return 0;
        if (k == 0x11) {
            if (s->flags & 8)
                return 0;
            if (s->field_3c != 0 && tls_dd08 && tls_1073c != 2)
                return s;
        }
        i++;
    }
    for (;;) {
        unsigned long op = (unsigned long)s->opcode;
        if (IsBranchOpcode(op) && (op == 0x59e || op == 0x5a0 || op == 0x597)) {
            if (PogoFgTailMergeCondBranch(s))
                s = s->next;
            else
                return 0;
        } else {
            s = s->next;
        }
    }
}
