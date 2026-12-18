// Dead-segment remapping in misc.obj.
#include "fleet/tuple_s057.h"

extern int g_103fa230;                              // PogoDataLayout
extern tagSYMBOL *Data;                             // ?Data@@3V?$AccessControlled@PAUtagSYMBOL@@VValidateNoWorkerWrite@@@@A
extern tagSYMBOL *Const;                            // ?Const@@3V?$AccessControlled@PAUtagSYMBOL@@VValidateNoWorkerWrite@@@@A
extern tagSYMBOL *Bss;                              // ?Bss@@3V?$AccessControlled@PAUtagSYMBOL@@VValidateNoWorkerWrite@@@@A
extern tagSYMBOL *DeadData;                         // ?DeadData@@3V?$AccessControlled@PAUtagSYMBOL@@VValidateNoWorkerWrite@@@@A
extern tagSYMBOL *DeadConst;                        // ?DeadConst@@3V?$AccessControlled@PAUtagSYMBOL@@VValidateNoWorkerWrite@@@@A
extern tagSYMBOL *DeadBss;                          // ?DeadBss@@3V?$AccessControlled@PAUtagSYMBOL@@VValidateNoWorkerWrite@@@@A

// @ 0x101d63a0 open layout: the build puts the tagged-segment path first and folds the dec chain into direct compares
void __fastcall MscSetDeadSegment(tagSYMBOL *sym)
{
    if (!g_103fa230)
        return;
    tagSYMBOL *seg = *(tagSYMBOL **)((char *)sym + 0xc);
    if (*(unsigned char *)((char *)sym + 0x20) & 0x20) {
        int tag = (signed char)*(char *)((char *)seg + 0x4c);
        tagSYMBOL *value = 0;
        unsigned char new_tag = 0;
        if (tag == 1) {
            if (*(tagSYMBOL **)((char *)seg + 0x5e) != Data)
                return;
            value = DeadData;
            new_tag = 0x22;
        } else if (tag == 3) {
            if (*(tagSYMBOL **)((char *)seg + 0x5e) != Bss)
                return;
            value = DeadBss;
            new_tag = 0x24;
        } else if (tag == 4) {
            if (*(tagSYMBOL **)((char *)seg + 0x5e) != Const)
                return;
            value = DeadConst;
            new_tag = 0x23;
        } else {
            return;
        }
        *(tagSYMBOL **)((char *)seg + 0x5e) = value;
        *(unsigned char *)((char *)seg + 0x4c) = new_tag;
        return;
    }
    tagSYMBOL *value;
    if (seg == Data)
        value = DeadData;
    else if (seg == Const)
        value = DeadConst;
    else if (seg == Bss)
        value = DeadBss;
    else
        return;
    *(tagSYMBOL **)((char *)sym + 0xc) = value;
}
