// Shared declarations for the listing code (list.obj).
#pragma once
#include "tuple.h"

struct tagSYMBOL;
struct TagModule {
    char field_0[0x394];
    int field_394;
};
struct tagFUNC;
struct tagBLOCK;
struct tagMOD;
struct initil;

// The compiler's thread-local listing state.  Named fields keep the offsets the disassembly shows.
struct LiState {
    char field_0[0x850];
    TagModule *module;                              // 0x850
    char field_854[0x30];
    void *listingFile;                              // 0x884
    int field_888;
    int field_88c;
    int field_890;
    void *field_894;
    char field_898[0x8ffc];
    void *source;                                   // 0x9894
    int field_9898;
    tagSYMBOL *segment;                             // 0x989c
    int column;                                     // 0x98a0
    void *funcTable;                                // 0x98a4
    char field_98a8[0x442c];
    int field_dcd4;
    int field_dcd8;
    int field_dcdc;
    int field_dce0;
    char field_dce4[0x10];
    int field_dcf4;
    int field_dcf8;
    char field_dcfc[0x8];
    int field_dd04;
    int field_dd08;
    char field_dd0c[0x2a30];
    int debugFlag;                                  // 0x1073c
};

extern __declspec(thread) LiState tls_0;

// Extra thread-local fields used by the still-open functions.  These are overlaid on the same TLS block at the
// offsets the disassembly shows; a separate view keeps the matched functions' field offsets unchanged.
struct LiStateExtra {
    char field_0[0x6e0];
    int field_6e0;
    char pad_6e4[0x9880 - 0x6e4];
    int field_9880;
    void *field_9884;
    int field_9888;
    int field_988c;
    int field_9890;
    char pad_9894[0xdcb0 - 0x9894];
    int field_dcb0;
    char pad_dcb4[0x11698 - 0xdcb4];
    int field_11698;
};

int LiPrint(const char *fmt, ...);
int __fastcall LiGetSrcLine(char *buf, unsigned long line);
void __fastcall LiStartComment();
int __fastcall LiAlignToSz(char *p, int len);
int __fastcall LiPrintSegEnd(tagSYMBOL *seg, tagSYMBOL *next);
char *__fastcall LiSizeToMasmSz(int type, short size);
char *__fastcall MdGetSegName(tagSYMBOL *sym);
void __fastcall LiSetColumn(int col);
void __fastcall LiPrintFloatObject(int size, char *data, long value);
void __fastcall LiPrintInitData(char *data, int count);
void __fastcall LiPrintInitObject(initil *p);
int __fastcall LiUndnameComment(tagSYMBOL *sym, int flag);
void __cdecl assert(char *msg, int line);
char *__fastcall list_namestring(tagSYMBOL *sym);

extern const char szNewline[];
extern char g_10028560[];
extern char g_10028320[];
extern char g_100285d0[];
extern char g_100285d8[];
extern char g_100285e0[];
// The assembly lister (list.obj). Layouts and names read off the code of 17.00.61030.
#pragma once
#include "tuple.h"
#include "pool.h"
#include <string>

struct tagSYM {
    char pad_0[4];
    tagSYMBOL *field_4;                             // a symbol to print, when present
    char pad_8[4];
    tagSYM *field_c;                                // inner symbol, when present
    char pad_10[0x10];
    int field_20;
};
struct tagFUNC;
struct tagMOD;
struct initil;
class rwlock {
public:
    void Release();
};

class AutoWriteLock {
public:
    rwlock *m_lock;                             // +0
    bool locked;                                // +4
    AutoWriteLock(rwlock *, char *, int);
};
extern rwlock *ListingBufferSpillLock;
struct tagSOURCEHASH;
struct _iobuf;

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> > ListerString;

class LISTER_BUFFER;

#pragma pack(push, 1)
struct tagSYMBOL {
    void *field_0;
    char *name;                                 // +4
    tagSYMBOL *segment;                         // +8
    int value;                                  // +0xc
    void *field_10;
    void *field_14;
    int offset;                                 // +0x18
    void *field_1c;
    unsigned short segindex;                    // +0x20
    unsigned char pad_22[0x34 - 0x22];
    unsigned char kind;                         // +0x34
    unsigned char pad_35;                       // +0x35
    unsigned char flags2;                       // +0x36
    unsigned char pad_37[4];                    // +0x37..+0x3a
    unsigned flags;                             // +0x3b
    int pos;                                    // +0x3f
    unsigned char pad_43[0xb6 - 0x43];
    LISTER_BUFFER *buffer;                      // +0xb6
};
#pragma pack(pop)

class LISTER_BUFFER {
public:
    void SetColumn(int);
    struct ListBufferSorter {
        bool operator()(LISTER_BUFFER *, LISTER_BUFFER *) const;
    };
    tagSYMBOL *symbol;                          // +0
    ListerString text;                          // +4, 0x18 bytes
    unsigned char field_1c;
    unsigned char spilled;                      // +0x1d
    unsigned char pad_1e[2];
    unsigned length;                            // +0x20
    unsigned filepos;                           // +0x24
    // sizeof = 0x28

    LISTER_BUFFER(tagSYMBOL *);
    void operator delete(void *) {}
    int Append(char *);
    void Print(_iobuf *) const;
    void Close();
    void Spill();
    void Unspill();
};

// Functions of this object file and its neighbours. The declarations give the public (mangled) names the check looks for.
int __cdecl LiPrint(const char *, ...);
int __cdecl LiPrintW(const wchar_t *, ...);
void LiSetColumn(int);
void LiStartComment();
int LiNextComment(int);
int LiUndnameComment(tagSYMBOL *, int);
unsigned long LiGetPrevLine(unsigned long);
void LiPrintRangeSrcLines(unsigned long, unsigned long);
void LiPrintFeSym(tagSYMBOL *);
void LiSpillBuffers();
void LiPrintBeSym(tagSYM *);
void LiPrintPublic(tagSYMBOL *);
void LiPrintExtern(tagSYMBOL *);
void LiPrintUninit(tagSYMBOL *);
void LiMarkSymListed(tagSYMBOL *);
void LiAddLineNum(unsigned long);
void LiPrintAssocSrcLines(unsigned long);
unsigned long LiPrintLineNum(unsigned long);
bool LiFSetNewFile();
void LiInitLineNumberList(tagFUNC *);
void LiPrintInit(initil *);
void LiPrintInitSym(initil *);
void LiPrintInitSymName(tagSYMBOL *, __int64, __int64);
unsigned LiPrintLabel(tagFUNC *, Tuple *, int *, unsigned *);
void LiSpillBuffer(tagSYMBOL *);
void LiInsertListerBuffer(void *, tagSYMBOL *);
void LiMdMasmListSymbols();
int PrintToBuffer(char *);
char *MdGetSegName(tagSYMBOL *);
tagSYMBOL *LiPrintSegDef(tagSYMBOL *, int);
tagSYMBOL *LiPrintSegEnd(tagSYMBOL *);

// Neighbouring modules
class SymbolEmission {
    static int __fastcall CompareSymOrderInternal(tagSYMBOL *, tagSYMBOL *);
public:
    static int call(tagSYMBOL *a, tagSYMBOL *b) { return CompareSymOrderInternal(a, b); }
};
tagSYMBOL *__fastcall symlook(unsigned, tagMOD *);
tagSYMBOL *__fastcall get_nonimport(tagSYMBOL *);
char *__fastcall list_namestring(tagSYMBOL *);
char *__fastcall list_segnamestring(tagSYMBOL *);
LISTER_BUFFER *__fastcall SSGetClosedListerBuffer(tagSYMBOL *);
void __fastcall ModWalkToBeEmittedSyms(void (*)(tagSYMBOL *));
void __fastcall MdPrintOrg(int);
unsigned __fastcall LinVirtualToPhysicalExtended(unsigned, wchar_t **, tagSOURCEHASH **);
void __fastcall LiSetCurSource(wchar_t *);
char *__fastcall cxx_undnamew(char *, int);
char *__fastcall cxx_undname_aux(char *, int, int);
unsigned __fastcall __NMSG_TEXT(unsigned);
void __fastcall io_fatal(int, wchar_t *, wchar_t *);
void *__fastcall p2malloc(int);
void __cdecl sub_101ce7e0(void *, ...);

// The C runtime headers declare these with dllimport, which is what makes cl emit
// the indirect IAT call seen in the original.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" int __stdcall WideCharToMultiByte(unsigned, unsigned, const wchar_t *, int, char *, int, const char *, int *);
void __fastcall assert(const unsigned short *, int);

// Globals without a public name: the name carries the address.
extern char g_10016660[6];                      // six-byte segment-name prefix
extern char g_100176cc[];                       // newline / indent format
extern char g_100176dc[];                       // tab format
extern char g_10028310[];
extern char g_10028320[];
extern char g_10028340[];
extern char g_10028404[];
extern char g_10028408[];
extern char g_1002840c[];
extern char g_10028418[];
extern char g_10028424[];
extern char g_10028430[];
extern char g_1002843c[];
extern char g_10028444[];
extern char g_1002844c[];
extern char g_10028460[];
extern char g_1002856c[];
extern char g_10028574[];
extern char g_10028578[];
extern char g_100285c8[];
extern char g_10028618[];
extern char g_1002861c[];
extern char g_100286f0[];
extern char g_100286f8[];
extern char g_10028700[];
extern char g_10028708[];
extern char g_10028710[];
extern char g_10028718[];
extern char g_10028720[];
extern char g_10028728[];
extern char g_10028730[];
extern char g_10028744[];
extern const char szNewline[];
extern unsigned char g_103e78df;                // chMdComment
extern void *g_103e7f54;                        // the listing file
extern void *g_103e7f5c;                        // ListingBufferSpillFile
extern int g_103e7f60;                          // ListingBufferSpillFileOffset
extern unsigned g_103e7f58;                     // TotalListingBufferByteCount
extern void *g_103e7f6d;                        // DeferSymbolEmission

// Thread-local state. The name carries the offset in the thread's block.
extern __declspec(thread) tagSYMBOL *tls_850;   // current module
extern __declspec(thread) void *tls_6b4;
extern __declspec(thread) int tls_6ec;
extern __declspec(thread) tagSYMBOL *tls_987c;
extern __declspec(thread) tagSYMBOL *tls_9880;
extern __declspec(thread) int tls_9888;
extern __declspec(thread) int tls_988c;
extern __declspec(thread) char *tls_9898;
extern __declspec(thread) tagSYMBOL *tls_989c;
extern __declspec(thread) int tls_98a0;          // current column
struct tagListFuncTable {                           // listing callbacks for segment symbols
    char pad[0x1c];
    tagSYMBOL *(__fastcall *segdef)(tagSYMBOL *, int);
    char pad2[4];
    tagSYMBOL *(__fastcall *segend)(tagSYMBOL *);
};
extern __declspec(thread) tagListFuncTable *tls_98a4;
extern const tagListFuncTable LiMdNativeFuncTable;
extern const tagListFuncTable LiMdWvmFuncTable;
extern __declspec(thread) int tls_123f4;         // non-zero for WVM functions
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) wchar_t *tls_dcc4;
extern __declspec(thread) void *tls_dd24;

#define chMdComment g_103e78df
#define ListingBufferSpillFile g_103e7f5c
#define ListingBufferSpillFileOffset g_103e7f60
#define TotalListingBufferByteCount g_103e7f58
#define DeferSymbolEmission g_103e7f6d
