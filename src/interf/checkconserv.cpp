// Checking whether a PAS index is conservatively aggregated.
#include "internal.h"

extern __declspec(thread) int tls_index;

struct ConservEntry {                                   // thread-local list of conservatively aggregated indexes
    ConservEntry *next;                                 // +0
    unsigned pas;                                       // +4
    char pad[8];
    unsigned char flags;                                // +0x10
};
extern __declspec(thread) ConservEntry *tls_conserv;    // TLS offset 0xecd0

// @ 0x10050f70 open layout: the original's split profile moves the "no entry" block into the cold area at 0x102a628f and uses a cmp/test chain that this build cannot place identically; the flag extraction (byte & 1, (byte >> 1) & 1) and the two outputs match.
void __fastcall ItfCheckConservAggregatePasIndex(unsigned pas, int *outA, int *outB)
{
    ConservEntry *e = tls_conserv;
    int a = 1, b = 1;
    if (e) {
        while (e->pas != pas) {
            e = e->next;
            if (!e)
                break;
        }
        if (e) {
            unsigned f = e->flags;
            a = f & 1;
            b = (f >> 1) & 1;
        }
    }
    *outA = a;
    *outB = b;
}
