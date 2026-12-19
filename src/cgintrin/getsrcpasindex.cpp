// Returns the source PAS index for a call or intrinsic tuple.
class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;    // 0x0c
    char pad_0d[0x3b];
    unsigned short op;     // 0x48
};

extern __declspec(thread) int tls_dcf4;
extern int FWvmSafe;

unsigned int __fastcall MscGetSrcPasIndex(Tuple *t);

extern __declspec(thread) char tls_8[];

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tls_dcf4) &State_dcf4()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(decltype(tls_dcf4) *)(state + 0xdcec);
}

// @ 0x101ac950 open 59% other: whole body; original keeps two separate comparisons for 0xb6a..0xb73 instead of unsigned range fold
unsigned int __fastcall CgiGetSrcPasIndex(Tuple *t)
{
    if (!State_dcf4() || FWvmSafe)
        return 0;
    if (t->kind == 0x12) {
        int op = (int)t->op;
        if (op >= 0xb6a) {
            if (op <= 0xb73)
                return 1;
        }
    }
    return MscGetSrcPasIndex(t);
}
