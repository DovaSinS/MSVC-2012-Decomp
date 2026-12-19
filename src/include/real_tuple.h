#pragma once
#pragma pack(push, 4)
#include "real_constant.h"
class Tuple {
public:
    char field_0[0x10];
    unsigned short type;
    char field_12[0x12];
    s_realt real;
    unsigned short Size() const { return type & 0xfff; }
};
#pragma pack(pop)

// The conversion body from fmath/real.cpp lets LTCG select the register convention.
int __cdecl _FMcheck(double *, short, int);
extern "C" int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}
