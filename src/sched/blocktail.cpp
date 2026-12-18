// Find the end of a scheduling block, looking through a bounded number of tuples.
class Tuple {
public:
    int field_0;
    Tuple *next;
    int opcode;                 // 8
    unsigned char kind;         // 0xc
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int field_10;
    int field_14;
    void *field_18;
    void *field_1c;
    int field_20;
    int field_24;
};

Tuple *SchmdTupEndsSchBlock(Tuple *t);
Tuple *SchmdBlockTailForPreSched(Tuple *start, Tuple *second);
extern __declspec(thread) int tls_11450;

// @ 0x10188910 open regalloc: the original keeps the first tuple in edi, last in esi, step count in ebx and walked tuple in ecx across the call; without whole-program optimization this source spills the count
// regalloc: the original keeps the first tuple in edi, the last in esi, the step count in ebx and the walked tuple in
// ecx across the SchmdTupEndsSchBlock call; without whole-program optimization this source spills the step count.
Tuple *__fastcall SchBlockTail(Tuple *start)
{
    Tuple *last = 0;
    Tuple *first = start;
    if (start->opcode == 0x597) {
        last = start;
        first = start->next;
    }
    Tuple *t = first;
    int steps = 0;
    if (t) {
        for (;;) {
            if (steps > 0x50)
                break;
            Tuple *tail = SchmdTupEndsSchBlock(t);
            if (tail)
                return tail;
            switch (t->kind) {
            case 0x11:
            case 0x13:
            case 0x1a: return t;
            case 0x18: return last;
            case 0x16:
                if (t->opcode == 0x597)
                    return last;
                break;
            }
            last = t;
            t = t->next;
            steps++;
            if (!t)
                break;
        }
    }
    if (tls_11450 == 0)
        return last;
    if (!last)
        return last;
    return SchmdBlockTailForPreSched(first, last);
}
