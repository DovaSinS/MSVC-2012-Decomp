// Region-constant tests over a tuple tree.

class Tuple {
public:
    void *vtable;    // 0
    Tuple *next;     // 4
    int opcode;      // 8
    unsigned char kind;  // 0xc
    char pad_d[0xb]; // 0xd
    Tuple *field_18; // 0x18
    char pad_1c[8];  // 0x1c
    Tuple *field_24; // 0x24
    char pad_28[8];  // 0x28
    Tuple *src;      // 0x30
};
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);

// @ 0x101595a0 forced 0,2,3,4,5,7,6,1,8,9
unsigned char __fastcall LoptIsTreeRegionConstant(Tuple *t)
{
    if (LoptIsRegionConstant(t))
        return 1;
    if (!((1u << t->kind) & 6))
        return 0;
    Tuple *q = t->field_24->field_18;
    if (!q)
        return 0;
    Tuple *s = q->src;
    if (!s)
        return 0;
    for (;;) {
        if (!LoptIsTreeRegionConstant(s))
            return 0;
        s = s->next;
        if (!s)
            return 1;
    }
}
