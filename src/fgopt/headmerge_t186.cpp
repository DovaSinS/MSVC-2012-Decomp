// Merging two head blocks in the fg DAG.
class Tuple;
struct S4 { char pad[4]; Tuple *field_4; };
class Tuple {
public:
    char pad0[4];
    Tuple *field_4;             // +4
    char pad8[0x1c];
    // ...
    static void __fastcall MoveBefore(Tuple *, Tuple *);
    static void __fastcall RemoveRange(Tuple *, Tuple *);
};
struct tagFGDAGGRAPH {
    char pad38[0x38];
    S4 *field_38;               // +0x38
    unsigned char field_3c;     // +0x3c
};
struct HeadMergeTls {
    char pad[0x10734];
    int field_10734;            // +0x10734
};
extern __declspec(thread) HeadMergeTls tls_8;
void __fastcall PogoFgFixMerge(Tuple *, Tuple *, Tuple *, Tuple *, Tuple *);
void __fastcall FgRelocateLabelsForMerge(Tuple *, Tuple *, Tuple *, Tuple *, unsigned long, int);
void __fastcall FgRemoveDeadRelocatedLabels();

// @ 0x101a8480 open regalloc: the full body and both cold paths are here, but the build keeps the third tuple argument in edi and the first DAG tuple in esi where the original keeps the argument on the stack and uses edi for the tuple
void __fastcall FgDoHeadMerge(tagFGDAGGRAPH *g1, tagFGDAGGRAPH *g2,
                              Tuple *arg3, Tuple *arg4, Tuple *arg5)
{
    Tuple *edi = g1->field_38->field_4;
    Tuple *ebx = g2->field_38->field_4;
    tagFGDAGGRAPH *save = g2;
    if (((HeadMergeTls *)&tls_8)->field_10734 == 2) {
        PogoFgFixMerge(arg4->field_4, ebx, arg3, edi, 0);
        g2 = save;
    }
    if (g2->field_3c & 1) {
        FgRelocateLabelsForMerge(arg4, ebx, arg3, edi, (unsigned long)-1, 1);
        FgRemoveDeadRelocatedLabels();
        Tuple::MoveBefore(edi, arg5);
        Tuple::MoveBefore(edi, arg3);
    } else if (arg5 != arg3) {
        Tuple::MoveBefore(edi, arg5);
        Tuple::MoveBefore(edi, arg3);
    }
    Tuple::RemoveRange(arg4->field_4, ebx);
}
