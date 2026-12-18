// build: ltcg /Ob1
#include "unwind.h"

enum _UNWIND_CODE_OPS;

// Each unwind code starts with a two-byte slot. Longer forms follow it
// with the low and then high halves of the operand.
// @ 0x1019d380 open schedule: the build loads the previous head early and stores the code fields after linking the new head
void UWMakeUnwindOp(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op,
                    unsigned char info, const char *const)
{
    tagUWLIST *code = (tagUWLIST *)getmem(0, sizeof(tagUWLIST));
    code->slots = 1;
    code->offset = (unsigned char)offset;
    code->operation = (unsigned char)op;
    code->info = info;
    code->next = region->codes;
    ++region->slots;
    region->codes = code;
}

// @ 0x1019d350 open frame: LTCG drops the unused name argument contents but omits the original extra stack word
void UWMakeUnwindOpShort(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op,
                         unsigned char info, const char *const name, unsigned value)
{
    UWMakeUnwindOp(region, offset, op, info, name);
    region->codes->operand[0] = (unsigned short)value;
    region->codes->slots = 2;
    ++region->slots;
}

// @ 0x1019d310 open frame: the instructions match except for the stack word reserved and released around the call
void UWMakeUnwindOpLong(tagWRAPRGN *region, int offset, _UNWIND_CODE_OPS op,
                        unsigned char info, const char *const name, unsigned value)
{
    UWMakeUnwindOp(region, offset, op, info, name);
    region->codes->operand[0] = (unsigned short)value;
    region->codes->operand[1] = (unsigned short)(value >> 16);
    region->codes->slots = 3;
    region->slots += 2;
}
