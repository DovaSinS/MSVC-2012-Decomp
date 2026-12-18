#include "lur.h"

extern __declspec(thread) int tls_f058;
extern __declspec(thread) int tls_f05c[0x20];

// @ 0x1016ff60 exact
void __fastcall LurRenameResetReductionRenaming()
{
    tls_f058 = 0;
    int *dst = tls_f05c;
    for (int i = 0; i < 0x20; ++i)
        dst[i] = 0;
}
