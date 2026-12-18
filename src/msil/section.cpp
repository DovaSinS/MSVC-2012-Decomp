// MSIL section helpers.
#include "msil.h"

struct _IMAGE_SECTION_HEADER {
    char name[8];
    unsigned VirtualSize;
    unsigned VirtualAddress;    // +0xc
    unsigned SizeOfRawData;     // +0x10
    unsigned PointerToRawData;
    unsigned field_18;
    unsigned field_1c;
    unsigned field_20;
    unsigned field_24;
    unsigned Characteristics;
};
struct _IMAGE_NT_HEADERS64 { char pad[6]; unsigned short NumberOfSections; };

// @ 0x10200960 exact
int __fastcall MSILRvaToSection(_IMAGE_SECTION_HEADER *sect, _IMAGE_NT_HEADERS64 *nt,
                                void *unused, unsigned long rva, _IMAGE_SECTION_HEADER **out)
{
    unsigned i = 0;
    unsigned short n = nt->NumberOfSections;
    for (; i < n; i++) {
        if (rva >= sect->VirtualAddress && rva < sect->VirtualAddress + sect->SizeOfRawData) {
            if (out)
                *out = sect;
            return i;
        }
        sect = (_IMAGE_SECTION_HEADER *)((char *)sect + 0x28);
    }
    return -1;
}
