// fgweight.obj: mark a zero-trip loop test.

struct Node {
    void *field_0;                                     // +0
    Node *field_4;                                     // +4
    Node *field_8;                                     // +8
    Node *field_c;                                     // +c
    char pad_10[0x24 - 0x10];
    int field_24;                                      // +24
    char pad_28[0xac - 0x28];
    void *field_ac;                                    // +ac
    int field_b0;                                      // +b0
    int field_b4;                                      // +b4
    int field_b8;                                      // +b8
};

struct tagARC {
    char pad_0[8];
    Node *field_8;                                     // +8
};

struct tagLOOP {
    char pad_0[0x18];
    void *field_18;                                    // +18
    char pad_1c[0xac - 0x1c];
    void *field_ac;                                    // +ac
    int field_b0;                                      // +b0
    int field_b4;                                      // +b4
    int field_b8;                                      // +b8
};

extern __declspec(thread) char tls_dc78[];
extern __declspec(thread) char tls_dc7c[];
void FgTakenNotTaken(Node *n, void *a, void *b);

// @ 0x101c2af0 open regalloc: the original keeps the arc node in esi and the loop in edi, evaluates the TLS bits with ebx, and calls FgTakenNotTaken with a hidden return slot; the build spills more temporaries and evaluates in a different order.
void __fastcall WGIdentifyZeroTripTest(tagARC *arc, tagLOOP *loop)
{
    Node *n = arc->field_8;
    if (!n->field_c || n->field_c->field_0)
        return;
    n = n->field_8;
    if (!n || n->field_4)
        return;
    n = n->field_8;
    if (!n->field_c || n->field_c->field_0)
        return;
    Node *taken;
    FgTakenNotTaken(n, &taken, 0);
    Node *bb = (Node *)taken->field_c;
    if (loop->field_ac != bb->field_ac)
        return;
    if (!loop)
        return;
    if (bb->field_b8 < ((Node *)loop->field_18)->field_b8)
        return;
    Node *tp = (Node *)(((char *)tls_dc78) + taken->field_24);
    if (*(char *)tp)
        return;
    ((char *)tls_dc7c)[n->field_b8] = 1;
}
