// Find a tuple in a range that uses the given value.
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char pad[0x22];                 // 0x0e..0x2f
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

int __fastcall ItfPartialInterf(Tuple *, Tuple *);
int __fastcall PpSsaIndir1Overlaps2(Tuple *, Tuple *);

// @ 0x1019aac0 open regalloc: the original keeps the range cursor in edi and the source cursor in esi; this compiler swaps them and also spills the range end to a stack slot
Tuple *__fastcall PpSsaUseInRange(Tuple *start, Tuple *last, Tuple *target)
{
    Tuple *end = last->next;
    for (Tuple *a = start; a != end; a = a->next) {
        if (a->flags & 1) {
            Tuple *src = a->src;
            while (src) {
                if (ItfPartialInterf(src, target)) {
                    if (src->kind != 6)
                        return a;
                    if (PpSsaIndir1Overlaps2(src, target))
                        return a;
                }
                src = src->next;
            }
        } else if (target->kind != 6) {
            return a;
        }
    }
    return 0;
}
