#include "fleet/list_s050.h"

void __fastcall MdPrintOrg(long displacement);

// @ 0x101cfa40 exact
void __fastcall LiPrintInitSymName(tagSYMBOL *sym, long size, tagSYMBOL *segment)
{
    tls_989c = LiPrintSegDef(segment, size);
    if (sym->offset != segment->pos) {
        MdPrintOrg(static_cast<long>(sym->offset) - segment->pos);
        tls_98a0 = 0;
        LiPrint(szNewline);
        segment->pos = sym->offset;
    }
    tls_98a0 += LiPrint("%s", list_namestring(sym));
    if (size) {
        LiSetColumn(8);
        tls_98a0 += LiPrint("DB");
        LiSetColumn(16);
        LiPrint("0%xH DUP (?)", size);
        tls_98a0 = 0;
        LiPrint(szNewline);
        segment->pos += size;
    }
}
