// The register allocation table.
#include <cstddef>

// One entry per register class; the flag at offset 9 says the register is in use.
struct RegTableEntry {
    unsigned char field_0[9];
    unsigned char used;
    unsigned char field_a[90];
};

extern __declspec(thread) RegTableEntry *tls_113f4;

// @ 0x101e40d0 exact
void __fastcall RegAllocate(unsigned long reg)
{
    tls_113f4[reg].used |= 0x10;
}
