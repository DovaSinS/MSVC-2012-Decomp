class Tuple {
public:
    void *vtable;
    Tuple *next;
    char field_8[0x28];
    Tuple *src;
    char field_34[4];
    unsigned char flags_38;
    static void TransferSrcs(Tuple *to, Tuple *from);
};

// Moves the sources of one tuple behind those of another.
// @ 0x1016d4d0 forced 0,4,5,1,2,3
void Tuple::TransferSrcs(Tuple *to, Tuple *from)
{
    Tuple *last = 0;
    for (Tuple *t = to->src; t; t = t->next)
        last = t;
    if (!last)
        to->src = from->src;
    else
        last->next = from->src;
    unsigned char flags = from->flags_38;
    from->src = 0;
    to->flags_38 |= flags & 1;
}
