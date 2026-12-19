#pragma once
// The constant lists store the twelve-byte form of the fmath real.
#pragma pack(push, 4)
struct s_realt {
    double value;
    short field_8;
    short precision;
};
#pragma pack(pop)
