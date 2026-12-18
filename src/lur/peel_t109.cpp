#include "lur.h"

extern __declspec(thread) int tls_ef8c;
extern __declspec(thread) int tls_1073c;

// The unrolling state a loop carries in its tagLUR.
struct PeelState {
    char field_0[0x18];
    int count_18;
    char field_1c[0xc];
    int field_28;
};

// @ 0x101ab860 open other: the original reads TLS with the fs:[2c] baked-offset model and loads the TLS array before tls_index; this build emits the array access second with a zero addend, so the prologue cannot match (the same artifact is noted for 0x101ebca0). The rare blocks are also moved to a cold area.
int __fastcall LurDeterminePeel(tagLOOP *loop)
{
    int enabled = tls_ef8c;
    if (!enabled)
        return 0;
    if (tls_1073c != 2)
        return enabled ? 3 : 0;
    PeelState *s = (PeelState *)loop->lur;
    int n = s->count_18;
    if (n <= 6)
        return n;
    if (s->field_28 > 0x1c)
        return 0;
    if (n >= 0xc)
        return 0;
    return n;
}
