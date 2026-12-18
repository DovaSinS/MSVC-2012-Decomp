// The set of physical registers a value of a given type starts in, on the machine the compiler targets.
#include "internal.h"
#include "tuple.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) tagBV *tls_5e8;          // free list of small bit vectors
extern __declspec(thread) tagBV *tls_11970;
extern __declspec(thread) tagBV *tls_11974;
extern __declspec(thread) tagBV *tls_11978;
extern __declspec(thread) tagBV *tls_1197c;
extern __declspec(thread) tagBV *tls_11980;
extern __declspec(thread) tagBV *tls_11984;
extern __declspec(thread) tagBV *tls_11988;
extern __declspec(thread) tagBV *tls_1198c;
extern __declspec(thread) tagBV *tls_11990;
extern __declspec(thread) tagBV *tls_11994;
extern __declspec(thread) tagBV *tls_11998;
extern __declspec(thread) tagBV *tls_1199c;
extern __declspec(thread) tagBV *tls_119a0;
extern __declspec(thread) tagBV *tls_119a4;
extern __declspec(thread) tagBV *tls_119ac;
extern __declspec(thread) tagBV *tls_119b0;

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall assert(void *context, unsigned code);
extern void *g_1003d200;

// @ 0x100693b0 open regalloc: same type tree, but the build keeps the TLS base in esi and the result in edi
// (the original uses edi for the TLS base and esi for the result) and spills the width; 516 bytes against 443.
tagBV * __fastcall NColMdGetInitialRegisters(TupleType type)
{
    unsigned base = (type.bits >> 12) & 0x1f;
    tagBV **free = &tls_5e8;
    tagBV *result = *free;
    if (!result) {
        result = (tagBV *)getmem(8, 8);
    } else {
        *free = *(tagBV **)result;
        *(int *)result = 0;
    }
    *(unsigned char *)((char *)result + 4) = 8;

    tagBV *src;

    if (base == 12) {
        unsigned w = type.bits & 0xfff;
        if (w == 4) {
            assert(g_1003d200, 0x29d);
            src = tls_11990;
        } else if (w == 8) {
            src = tls_11994;
        } else if (w == 16) {
            src = tls_11984;
        } else if (w == 32) {
            src = tls_11988;
        } else {
            src = tls_1198c;
        }
    } else if (base > 12) {
        if (base == 13) {
            unsigned w = type.bits & 0xfff;
            if (w == 8) {
                assert(g_1003d200, 0x276);
                src = tls_11990;
            } else if (w == 16) {
                src = tls_119a0;
            } else {
                src = tls_11998;
            }
        } else if (base == 14) {
            unsigned w = type.bits & 0xfff;
            if (w == 4) {
                assert(g_1003d200, 0x282);
                src = tls_11990;
            } else if (w == 8) {
                src = tls_11994;
            } else if (w == 16) {
                src = tls_11994;
            } else {
                assert(g_1003d200, 0x290);
                src = tls_1198c;
            }
        } else {
            assert(g_1003d200, 0x2af);
            src = tls_119a4;
        }
    } else if (base <= 0) {
        assert(g_1003d200, 0x2af);
        src = tls_11980;
    } else if (base > 3) {
        if (base == 5) {
            unsigned w = type.bits & 0xfff;
            if (w == 4) {
                assert(g_1003d200, 0x2ab);
                src = tls_1199c;
            } else if (w == 8) {
                src = tls_119b0;
            } else if (w == 16) {
                src = tls_11988;
            } else {
                src = tls_1197c;
            }
        } else if (base == 6) {
            src = tls_119ac;
        } else {
            assert(g_1003d200, 0x2af);
            src = tls_119a4;
        }
    } else {
        unsigned w = type.bits & 0xfff;
        if (w == 1) {
            src = tls_1197c;
        } else if (w == 2) {
            src = tls_11978;
        } else if (w == 4) {
            src = tls_11974;
        } else if (w == 8) {
            src = tls_11970;
        } else {
            assert(g_1003d200, 0x276);
            src = tls_1199c;
        }
    }
    SbvCopy(result, src);
    return result;
}
