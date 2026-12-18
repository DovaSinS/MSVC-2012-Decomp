// Comment and symbol listing helpers.
#include "fleet/list_s050.h"

// @ 0x101cec50 exact
void LiMdMasmListSymbols()
{
    ModWalkToBeEmittedSyms(LiPrintPublic);
    ModWalkToBeEmittedSyms(LiPrintExtern);
    ModWalkToBeEmittedSyms(LiPrintUninit);
    ModWalkToBeEmittedSyms(LiMarkSymListed);
}

// @ 0x101d0930 exact
void LiStartComment()
{
    tls_98a0 += LiPrint(g_10028574, chMdComment);
}

// @ 0x101cedd0 open schedule: the original keeps esi (TLS base) live from entry and pushes the format at each branch end
int LiNextComment(int x)
{
    if (x) {
        LiSetColumn(0x38);
        LiStartComment();
        LiPrint(g_100176cc);
    } else {
        LiPrint(g_10028578);
    }
    tls_98a0 += LiPrint(0);
    return 0;
}

// @ 0x101cf270 open frame: after list_namestring the compiler uses the fs:[0] TLS-address form instead of the original's fs:[2Ch] + hardcoded offset
void LiPrintFeSym(tagSYMBOL *sym)
{
    if (!sym) return;
    char *name = list_namestring(sym);
    tls_98a0 += LiPrint(g_10028320, name);
}

// @ 0x101cef20 open schedule: the original saves esi at entry and keeps a common tail block for LiPrintFeSym
void LiPrintBeSym(tagSYM *sym)
{
    if (!sym) return;
    tagSYM *p = sym;
    if (p->field_c) p = p->field_c;
    tagSYMBOL *q = p->field_4;
    if (q) {
        LiPrintFeSym(q);
        return;
    }
    tls_98a0 += LiPrint(g_1002856c, p->field_20);
}

// @ 0x101ceee0 open frame: the compiler needs push esi to keep line across LiGetPrevLine, and uses fs:[0] instead of fs:[2Ch]
void LiPrintAssocSrcLines(unsigned long line)
{
    if (!tls_9880) return;
    if (!tls_987c) return;
    LiPrintRangeSrcLines(LiGetPrevLine(line), line + 1);
}

// @ 0x101cfe90 exact
unsigned long LiPrintLineNum(unsigned long n)
{
    LiPrint(g_10028744, n);
    tls_98a0 = 0;
    LiPrint(szNewline);
    return n;
}
