// Small global helpers of optdbg.obj.
#include "fleet/optdbg_s038.h"

// @ 0x101dcf00 open schedule: the compiler hoists the load of field_6 ahead of the shifts and combines (v>>17)<<4 into (v>>13)&0xfff0
void UnpackUdtMember(DEFRANGESYMREGISTERREL &rel, unsigned value)
{
    rel.field_4 = (unsigned short)value;
    rel.flag = (value >> 16) & 1;
    rel.reg = value >> 17;
}
