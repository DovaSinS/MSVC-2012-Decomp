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

// @ 0x101f49c0 open regalloc: the original keeps the TLS block base in edi from the top; the build reloads it in esi

void __fastcall WvmMdModuleBegin(unsigned short *name)
{
    tagTLSOUTPUT *out = tls_0;
    LiPrint(g_1003af78);
    out->column = 0;
    LiPrint(szNewline);
    LiPrintW(g_1003afa8, name);
    out->column = 0;
    LiPrint(szNewline);
}
