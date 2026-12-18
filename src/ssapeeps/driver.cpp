#include <stddef.h>

struct tagFUNC;

extern __declspec(thread) int tls_11cc4;

void __fastcall SsaSetContainingBlocks(tagFUNC *func);
void __fastcall SsaPeepIterations(tagFUNC *func);
void __fastcall PpSsaCombineStores(tagFUNC *func);
void __fastcall CleanSsa(tagFUNC *func, int arg);
void __fastcall PpSsaDeadStores(tagFUNC *func);

// @ 0x1007ce80 open other: the original leaves edx untouched before CleanSsa (whole-program knowledge that the argument is dead); the source needs xor edx,edx
void __fastcall SsaPeeps(tagFUNC *func, int arg)
{
    tls_11cc4 = 1;
    SsaSetContainingBlocks(func);
    SsaPeepIterations(func);
    PpSsaCombineStores(func);
    CleanSsa(func, 0);
    PpSsaDeadStores(func);
    (void)arg;
}
