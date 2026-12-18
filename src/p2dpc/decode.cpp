#include "p2dpc.h"

extern "C" {
    __declspec(dllimport) void *__stdcall CoTaskMemAlloc(unsigned);
    __declspec(dllimport) void __stdcall CoTaskMemFree(void *);
    __declspec(dllimport) void *__stdcall InterlockedCompareExchange(void *, void *, void *);
}

#pragma pack(push, 1)
struct folder_encoder_details {
    struct EncodedData {
        int size;             // 0x0
        char pad[5];          // 0x4..0x8
        unsigned char flag9;  // 0x9
        void *decoded;        // 0xa
        bool __thiscall Decode();
    };
};
#pragma pack(pop)

// @ 0x1022cc90 open regalloc: original keeps the source pointer in edx and seed in ecx; this build uses different registers and a larger frame.
bool __thiscall folder_encoder_details::EncodedData::Decode()
{
    if (decoded)
        return true;
    void *buf = CoTaskMemAlloc(size);
    if (!buf) {
        flag9 = 1;
        return decoded != 0;
    }
    unsigned seed = 0xfff7fff;
    if (size > 0) {
        const unsigned char *src = (const unsigned char *)((const char *)this + 5);
        unsigned char *dst = (unsigned char *)buf;
        int i = 0;
        while (i < size) {
            unsigned char c = *src++;
            c ^= (unsigned char)seed;
            *dst++ = c;
            seed = seed * 0x3ffeffff;
            ++i;
        }
    }
    if (!InterlockedCompareExchange(&decoded, buf, 0)) {
        CoTaskMemFree(buf);
        return false;
    }
    return true;
}
