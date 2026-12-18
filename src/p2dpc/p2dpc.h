// Shared declarations for the p2dpc (HLSL/DPC emitter) functions.
#pragma once

#include "pool.h"
#include <sstream>

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<7, char> > PoolString;
typedef std::basic_stringstream<char, std::char_traits<char>, UTCPoolAllocator<7, char> > PoolStringStream;

struct tagSYM;
struct tagFUNC;
struct Tuple;
struct ptrInfo;
struct tagSYMWALKDATA;
struct TAddrOf;
struct callStubInfo {
    unsigned short *moduleNameWide;
    const char *moduleName;
    unsigned short *__thiscall GetModuleName();
};

enum BASE_TYPE_ID_TYPE {
    BT_UNKNOWN = 0,
};

class DPCCodeEmitter {
public:
    struct CFInfo {
        int f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11;
        CFInfo();
    };
    int pad[0x38];      // 0..0xdf
    char *tmpBuffer;    // 0xe0
    int tmpBufferSize;  // 0xe4
    class TextBuffer {
    public:
        TextBuffer();
        PoolStringStream streamObj;  // 0x0 (size 0xb0)
        int field_b0, field_b4, field_b8, field_bc;
        template <class T> void __thiscall Append(T v);
        void __cdecl Format(const char *fmt, ...);
        const char *__thiscall GetCString();
    };
protected:
    void __cdecl SprintfToTmpBuffer(const char *fmt, ...);
    static void __fastcall MarkSymToDeclCallback(tagSYMWALKDATA *walkData);
};
