// Peeling a loop in the loop unroller (lur.obj).
#pragma pack(push, 1)
struct TlsState {
    char pad[0x1073c];
    int probeKind;
};
#pragma pack(pop)
extern __declspec(thread) TlsState tls_0;
class Tuple;
struct tagFUNC;
struct tagLOOP;

Tuple *__fastcall LurGuardAndPeel(tagFUNC *fn, tagLOOP *loop, int count, Tuple **guard, int flags);
void __fastcall PogoLurGuardAndPeel(tagLOOP *loop, int count, Tuple *tuple);

extern __declspec(thread) int tls_1073c;

// @ 0x101d3160 exact
void __fastcall LurPeelLoop(tagFUNC *fn, tagLOOP *loop, int count)
{
    struct { Tuple *first; Tuple *guard; } guards;
    LurGuardAndPeel(fn, loop, count, &guards.guard, 0);
    if (tls_0.probeKind == 2)
        PogoLurGuardAndPeel(loop, 0, 0);
}
