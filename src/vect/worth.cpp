// The vectoriser's worth-it gate.
#include "vect.h"

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_123f4;

struct tagFUNC {
    char field_0[0xc];
    void *field_c;
};

// @ 0x101a2980 exact
bool __fastcall VectWorthIt(tagFUNC *func)
{
    if (tls_1073c == 1 || tls_123f4 != 0)
        return false;
    return func->field_c != 0;
}
