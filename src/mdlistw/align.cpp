// Front matter for each emitted function: the alignment and origin directives.
#include "fleet/mdlistw_s058.h"

// @ 0x101f4320 exact
void __fastcall MdPrintAlign(long align)
{
    LiSetColumn(8);
    tls_98a0 += LiPrint(g_1003af68);
    LiSetColumn(16);
    tls_98a0 += LiPrint(g_10028750, align);
}

// @ 0x101f58e0 exact
void __fastcall WvmMdPrintOrg(long origin)
{
    LiSetColumn(8);
    tls_98a0 += LiPrint(g_1003ae74);
    LiSetColumn(16);
    tls_98a0 += LiPrint(g_10028750, origin);
}

// @ 0x101f49c0 exact

void __fastcall WvmMdModuleBegin(unsigned short *name)
{
    // The column word is at +0x98a0 in the thread block; cache the block
    // base itself (&tls_98a0 - 0x98a0) so both stores address it directly.
    tagTLSOUTPUT *out = (tagTLSOUTPUT *)((char *)&tls_98a0 - 0x98a0);
    LiPrint(g_1003af78);
    out->column = 0;
    LiPrint(szNewline);
    LiPrintW(g_1003afa8, name);
    out->column = 0;
    LiPrint(szNewline);
}
