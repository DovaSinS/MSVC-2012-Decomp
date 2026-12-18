struct Subscript {
    Subscript *next;
};

// The last subscript of a chain.
// @ 0x101b38f0 exact
Subscript *GetLastSubscript(Subscript *s)
{
    while (s->next)
        s = s->next;
    return s;
}
