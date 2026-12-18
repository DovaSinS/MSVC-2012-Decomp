// guiddef.h's operator==, which the compiler kept as a function.
struct _GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

extern "C" int IsEqualGUID(const _GUID &a, const _GUID &b);

// @ 0x101b3f90 exact
extern "C" bool operator==(const _GUID &a, const _GUID &b)
{
    return !!IsEqualGUID(a, b);
}
