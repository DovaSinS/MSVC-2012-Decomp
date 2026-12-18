// Move generated EH code out of the way.
class Tuple {
public:
    char pad[0x4];
    void *field_4;
    char pad2[0x10];
    void *field_18;
};
void __fastcall MoveRangeBefore(void *, void *, void *);

// @ 0x101f97e0 open regalloc: the original loads the stack argument into eax first, the build uses ecx directly
void __fastcall WvmEhMoveCodeOut(Tuple *a, Tuple *b, Tuple *c)
{
    void *first = c->field_4;
    MoveRangeBefore(first, a, b->field_18);
}
