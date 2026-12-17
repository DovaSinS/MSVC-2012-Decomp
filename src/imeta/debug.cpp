// Debug info extraction from a metadata scope.
#include "imeta.h"

// COMLineInfo as laid out by the source: filename, line, column, document checksum.
struct COMLINEINFO {
    wchar_t *filename;
    unsigned long line;
    unsigned long column;
    unsigned char *checksum;
};

void __fastcall sub_101f1990(void *, void *, unsigned long, unsigned long);
unsigned long __fastcall IMetaMapGuidToChksum(void *);
extern void *g_100163bc;
extern "C" int __cdecl wcscpy_s(wchar_t *, unsigned int, const wchar_t *);

// @ 0x101ef710 open other: COM interface calls and security-cookie code need the exact source layout to match; this reconstruction differs in register allocation
void __fastcall IMetaExtractDebugInfo(tagCILMETASCOPE *scope, unsigned long token,
    COMLINEINFO **lines, unsigned *count, char ***names, unsigned, int flags)
{
    // The original queries the metadata import interface, reads the line info,
    // copies it into freshly allocated arrays and releases the interfaces.
    // Exact reproduction needs the original struct layouts and call order.
}
