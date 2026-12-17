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
// Layouts and declarations for the DPC/HLSL emitter in p2dpc.obj.
// Offsets are read off the code of 17.00.61030.  Members are declared with their public names so
// the compiler mangles calls exactly as they appear in c2.dll; the comparison resolves them by name.
#pragma once

class Tuple;
class TupleType;
enum BASE_TYPE_ID_TYPE;
struct tagSYM;
struct tagSYMLIST;
struct tagFUNC;
struct tagLOOP;
struct tagBLOCK;
struct TupleType;
struct ptrInfo;
struct TAddrOf;
struct tagSYMBOL;

// std::vector<Tuple *, UTCPoolAllocator<7, Tuple *> >: push_back is an exact public name.
template <int N, class T> class UTCPoolAllocator;
namespace std {
template <class T, class A> class vector { public: void push_back(T const &); };
}
struct VecOwner7 {
    char field_0[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *vec;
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
    class TextBuffer {
    public:
        template <class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
    };
    char field_0[0xc];
    Tuple *first;                                   // +0xc, pushed to the output vector
    void *symmap;                                   // +0x10, a std::map
    VecOwner7 *tupleVecOwner;                       // +0x14, its +0x7c is the vector
    TextBuffer text;                                // +0x18
    char field_19[0xd8 - 0x18 - 1];
    unsigned field_d8;
    unsigned field_dc;
    unsigned field_e0;
    unsigned field_e4;
    unsigned field_e8;
    unsigned field_ec;
    unsigned field_f0;

protected:
    void GenReadDouble(Tuple *, Tuple *);
    template <int N> void GenSizeCheck(Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    void GenVarUse(Tuple *, int, int, int);
    void GenDoubleUse(Tuple *, int);
    void GenOffset(Tuple *, unsigned);
    void GenMemResourceLoad(Tuple *, unsigned, int);
    void GenMemResourceStoreStart(Tuple *, unsigned, int);
    void GenMemResourceStoreComplete();
    void GenReinterpreter(Tuple *);
    void GenLvalue(Tuple *);
    void GenDefaultPrimType();
    void GenShortVectorType(int, unsigned);
    void GenSideEffectsForSym(tagSYM *);
    unsigned GenAssignmentOperator(Tuple *);
    void GenArrayUse(Tuple *, unsigned, int);
    unsigned GenMemResourceNameToTmp(unsigned, const ptrInfo &);
    __declspec(noinline) static int __fastcall UseDwordType(TupleType);
    static int __fastcall UseDwordType(Tuple *);
    static unsigned __fastcall GetTupHLSLSize(Tuple *);
    static unsigned __fastcall GetSymHLSLSize(tagSYM *);
    static unsigned __fastcall GetSymHLSLArraySize(tagSYM *);
    static int __fastcall UseArray(tagSYM *);
    static int __fastcall InLoopNest(tagLOOP *, tagBLOCK *);
};

// Unnamed helpers of p2dpc.obj (free functions, __fastcall).
extern "C" {
void __fastcall sub_102342d0();
void __fastcall sub_10234230(Tuple *, unsigned);
void __fastcall sub_10234380(void *, unsigned);
void __fastcall sub_102348a0(tagSYM *);
void __fastcall sub_102349c0(unsigned);
void __fastcall sub_10234970(unsigned);
void __fastcall sub_10234a20(tagSYM *);
void __fastcall sub_10235210(void *, void *, void *);
void __fastcall sub_10233c40(void *);
void __fastcall sub_10236600(void *);
void __fastcall sub_10236440(void *, unsigned);
void __fastcall sub_10236040(void *, unsigned);
void __fastcall sub_10236640(void *, void *);
void __fastcall sub_10236f60(void *, unsigned);
void __fastcall sub_1022c8a0(void *, void *);
void __fastcall SbvNextEx(void *, void *);
void __fastcall SbvTestBit(unsigned, unsigned);
void __fastcall SymFindEquiv(void *, void *, int, int, void *);
void __fastcall SymSetSyDef(void *);
void __fastcall GetAddrOf(void *, void *, void *);
void __fastcall SetAddrOf(void *, void *, void *, int);
}

// Global data and strings by address.
extern char g_10019430[];
extern char g_1001b198[];
extern char g_1001d620[];
extern char g_1001d694[];
extern char g_10021de8[];
extern char g_10021ea8[];
extern char g_10021f78[];
extern char g_10021fe0[];
extern char g_10022010[];
extern char g_10022028[];
extern char g_10027a9c[];
extern char g_10028538[];
extern char g_1002853c[];
extern char g_10028578[];
extern char g_1002a890[];
extern char g_1002bb2c[];
extern char g_1002bb30[];
extern char g_1002bb34[];
extern char g_1002d548[];
extern char g_1002d62c[];
extern char g_1002d630[];
extern char g_1002d634[];
extern char g_1002d638[];
extern char g_1003afdc[];
extern char g_1003d9e0[];
extern char g_1003d9e8[];
extern char g_1003da20[];
extern char g_1003dac8[];
extern char g_1003dcec[];
extern char g_1003e0ec[];
extern char g_1003e0f8[];
extern char g_1003eac0[];
extern char g_1003eac4[];
extern void *g_103fa598;
extern void *g_102e7684;
extern int tls_index;
