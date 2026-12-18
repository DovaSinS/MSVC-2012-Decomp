// The "does not throw" property of a bottom-up summary.
#include "internal.h"

struct tagSYMBOL;

extern int g_103e5f30;                          // CGnodes
extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dd00;

class BottomUpInformation {
    unsigned char field_0[0x3a];
    unsigned char : 4;
    unsigned char ipIsNoThrow : 1;              // 0x3a bit 4
    unsigned char : 3;
public:
    bool get_ipIsNoThrow();
    static bool __fastcall IsReadDeterministic(tagSYMBOL *sym);
};

// A bottom-up summary hangs off the call-graph node that starts at the symbol pointer.
struct BuiHolder {
    tagSYMBOL *sym;                             // 0x00
    char pad[0x48];
    BottomUpInformation info;                   // 0x4c
};

// @ 0x1010bda0 exact
bool BottomUpInformation::get_ipIsNoThrow()
{
    BuiHolder *holder = (BuiHolder *)((char *)this - 0x4c);
    if (g_103e5f30 == 0 || tls_dd00 != 0 || !IsReadDeterministic(holder->sym))
        return false;
    return ipIsNoThrow;
}
