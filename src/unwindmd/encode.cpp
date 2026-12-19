#include "unwind.h"

// @ 0x10192730 open 89% regalloc: the loop uses a source displacement relative to out instead of advancing ebx independently
void UWFlattenUnwindOps(tagWRAPRGN *region)
{
    unsigned slots = region->slots;
    unsigned size = (slots + (slots & 1)) * sizeof(unsigned short);
    if (!size)
        return;
    unsigned short *out = (unsigned short *)getmem(0, size);
    region->flatCodes = out;
    for (tagUWLIST *code = region->codes; code; code = code->next) {
        // The offset and operation form the first slot, followed by operands.
        unsigned short *src = (unsigned short *)&code->offset;
        for (int i = 0; i < code->slots; ++i)
            *out++ = *src++;
    }
    if (region->slots & 1)
        *out = 0;
}

struct RegisterInfo {
    char field_0[0x2c];
    unsigned index;
    char field_30[0x34];
};
extern __declspec(thread) RegisterInfo *tls_113f4;
extern __declspec(thread) tagUWLIST tls_119fc[32];

// @ 0x1019ef50 open 85% schedule: loads the register index before selecting the bank and scales esi instead of edx
void UWAddSaveItem(tagUWLIST *code, unsigned long reg)
{
    unsigned bank = reg > 16 ? 16 : 0;
    tagUWLIST *save = &tls_119fc[bank + tls_113f4[reg].index];
    if (!save->slots) {
        *save = *code;
        save->next = 0;
        save->offset = 0;
    }
}
