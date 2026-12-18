// Accessors for the state hung off a symbol table entry.
#include <intrin.h>

struct tagSYMBOL;
class LISTER_BUFFER;
struct _WPAANALYSIS;

enum tagSSR_TYPE {
    SSR_OTHER = 0,
    SSR_FUNC = 14,
};

tagSSR_TYPE __fastcall SsrGetKind(tagSYMBOL *);

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned CodePage, unsigned long dwFlags, const char *lpMultiByteStr,
    int cbMultiByte, unsigned short *lpWideCharStr, int cchWideChar);

// Offsets are read off the disassembly of this object file. The fields live at
// byte offsets that do not follow the natural alignment, so pack the struct.
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0x04];              // 0x00
    char *name;                     // 0x04  the name in the source encoding
    char pad_08[0x3a];              // 0x08
    long pogoLive;                  // 0x42  bit 0: marked live by PGO
    char pad_46[0x12];              // 0x46
    void *field_58;                 // 0x58
    char pad_5c[0x5a];              // 0x5c
    LISTER_BUFFER *closedBuffer;    // 0xb6
};

struct WpaHolder {
    char pad_00[0xaa];              // 0x00
    _WPAANALYSIS *wpa;              // 0xaa
};
#pragma pack(pop)

class LISTER_BUFFER {
public:
    char pad_00[0x1c];              // 0x00
    unsigned char closed;           // 0x1c
};

// @ 0x101e0b70 exact
bool __fastcall SSMarkIsPogoLive(tagSYMBOL *sym)
{
    return !_interlockedbittestandset(&sym->pogoLive, 0);
}

// @ 0x101e0b10 exact
LISTER_BUFFER *__fastcall SSGetClosedListerBuffer(tagSYMBOL *sym)
{
    LISTER_BUFFER *buf = sym->closedBuffer;
    if (buf && buf->closed)
        return buf;
    return 0;
}

// @ 0x101e0b30 open regalloc: the original keeps the TLS base in esi and recomputes the buffer address for the return;
// this build keeps the buffer in esi and moves it to eax
extern __declspec(thread) unsigned short tls_3898[0x1020]; // the converted name

unsigned short *__fastcall SSGetUnameW(tagSYMBOL *sym)
{
    MultiByteToWideChar(0xfde9, 0, sym->name, -1, tls_3898, 0x1020);
    return tls_3898;
}

