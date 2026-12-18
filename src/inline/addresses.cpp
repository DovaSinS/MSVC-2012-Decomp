// Counting actual addresses at a call site and the point-to-inline candidate test.
#include "fleet/tuple_s012.h"

struct tagFUNC {
    char pad_0[0xe4];
    int flags_e4;
};
struct tagSYMBOL {};

struct TlsCounters {
    char pad_1073c[0x1073c];
    int state;
};
extern __declspec(thread) TlsCounters tls_1073c;

struct TlsFlags {
    char pad_123f4[0x123f4];
    int flag;
};
extern __declspec(thread) TlsFlags tls_123f4;

extern void *__fastcall SSGetBESym(void *p);
extern int __fastcall UsesMBArg(Tuple *t);
extern void __fastcall p2type(void *out, int op, int a, void *b);
extern int __fastcall MscHasStructParam(void *p, void *t);
extern int __fastcall IsCompatibleWith(void *p, void *t);
extern int __fastcall InlBadSegmentCrossing(void *sym, void *be);

// @ 0x10095a00 open layout: profiled cold blocks and the base-block scan do not match byte-exactly
int __fastcall NumActualAddresses(tagFUNC *f, Tuple *t, Tuple *end)
{
    int count = 0;
    if (f->flags_e4 & 0x40)
        return 0;
    Tuple *d = *(Tuple **)((char *)f + 4);
    Tuple *e = *(Tuple **)((char *)end + 0x30);
    if (!d)
        d = *(Tuple **)((char *)e + 4);
    Tuple *s = *(Tuple **)((char *)t + 0x2c);
    while (d) {
        unsigned char k = d->kind;
        if (((1u << (k & 0x1f)) & 6) != 0) {
            Tuple *inner = *(Tuple **)((char *)d + 0x24);
            inner = inner ? *(Tuple **)((char *)inner + 0x18) : 0;
            if (inner) {
                if (*(int *)((char *)inner + 8) == 0x50d) {
                    Tuple *ee = *(Tuple **)((char *)inner + 0x30);
                    if (((1u << (ee->kind & 0x1f)) & 0x18) != 0 || ee->kind == 7) {
                        count++;
                        *(void **)((char *)s + 0x24) = ee;
                    }
                } else if (*(int *)((char *)inner + 8) == 0x524 && tls_123f4.flag) {
                    count++;
                    *(void **)((char *)s + 0x24) = inner;
                }
            }
        }
        d = d->next;
    }
    return count;
}

int __fastcall NumCanSubstituteActualAddresses(Tuple *t, int n);

int __fastcall InlCallTupleIsPtInlCandidate(Tuple *t, tagFUNC *f, tagSYMBOL *sym, int flag);
