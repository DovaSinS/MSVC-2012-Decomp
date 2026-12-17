// Register arguments of the x64 calling convention: rcx, rdx, r8, r9.
#include "tuple.h"

extern __declspec(thread) int tls_116bc;            // how many the current call has used

// The index of the next free argument register, or -1.
// @ 0x10199060 exact
int LoFindArgReg()
{
    if (tls_116bc < 4)
        return tls_116bc++;
    return -1;
}
