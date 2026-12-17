// build: /GS
#include "list.h"

// Print a range of source lines into the listing.
// @ 0x101cffb0 open
// schedule: one byte differs: the compiler reuses bl (known zero) for `cmp byte [buf], bl` where the original has
// `cmp byte [buf], 0`. Everything else, including both neg/sbb bool idioms and the delayed inc, is byte-exact.
void LiPrintRangeSrcLines(unsigned long first, unsigned long last)
{
    unsigned long limit = last;
    volatile char line[0x804];
    tls_0.column = 0;
    LiPrint(szNewline);
    if (first <= limit) {
        for (;;) {
            unsigned char done = !LiGetSrcLine((char *)line, first);
            if (line[0]) {
                LiStartComment();
                tls_0.column += LiPrint(g_10028560, first, (const char *)line);
                if (!done) {
                    if (line[0]) {
                        unsigned char found = !LiGetSrcLine((char *)line, first);
                        tls_0.column += LiPrint(g_10028320, (const char *)line);
                        found = !found;
                        if (found)
                            break;
                    }
                }
            }
            if (++first > limit)
                break;
        }
    }
    tls_0.column = 0;
    LiPrint(szNewline);
}
