// Printing the names and contents of initialised data.
#include "fleet/mdlistw_s058.h"

// The running count of bytes emitted for a segment is kept in a header just past 0x3f.
#pragma pack(push, 1)
struct tagInitCount {
    char pad[0x3f];
    int count;
};
#pragma pack(pop)

// @ 0x101f54c0 open schedule: the build pops the last argument before loading [ebp+8]; the original does the reverse
void __fastcall WvmMdPrintInitSymName(tagSYMBOL *sym, long value, tagSYMBOL *state, initil *init)
{
    LiPrintFeSym(sym);
    tls_98a0 += LiPrint(g_10028404);
    if (value) {
        tls_98a0 = 0;
        LiPrint(szNewline);
        LiSetColumn(8);
        tls_98a0 += LiPrint(g_1003ae74);
        LiSetColumn(16);
        tls_98a0 += LiPrint(g_10028750, value);
    }
    tagInitCount *count = (tagInitCount *)state;
    count->count += value;
}

// @ 0x101f5550 exact
void __fastcall WvmMdPrintInitSymNameSeg(tagSYMBOL *sym, tagSYMBOL *segment, initil *init)
{
    tls_989c = sub_101d00b0(segment);
    if (init) {
        int before = segment->count;
        segment->count = before + WvmMdPrintInit(init);
        tls_98a0 = 0;
        LiPrint(szNewline);
    }
    if (segment) {
        int start = sym->sectStart;
        if (start != segment->count) {
            WvmMdPrintOrg(start - segment->count);
            tls_98a0 = 0;
            LiPrint(szNewline);
            segment->count = sym->sectStart;
        }
    }
}
