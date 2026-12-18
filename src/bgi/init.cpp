// Buffer guard initialization.
#include "fleet/bgi_main.h"

// Helpers in other objects.
bool __fastcall CompileTargetsClr();
unsigned int __fastcall newkey();
tagSYMBOL *__fastcall newseg(const char *name, char *sec, unsigned int key, int n1, int n2);

extern void *ModListHead;
extern int BGIEnabled;
extern int g_103e7954, g_103e7958, g_103e795c, g_103e7960, g_103e7964, g_103e7968, g_103e796c, g_103e7970;
extern int g_103e7974, g_103e7978, g_103e798c, g_103e7984, g_103e7990, g_103e7994, g_103e7998, g_103e799c;
extern char *g_100163a4;
extern char *g_10027f54, *g_10027f5c;

struct ThreadData { char pad[0x854]; int field_854; };
extern __declspec(thread) volatile ThreadData tls_0;

// @ 0x101c4160 open schedule: the compiler delays the callee-saved prologue past the first call and reorders the global stores after the loop exit
void __fastcall BGIInit()
{
    int ebx = 0;
    void *mod = ModListHead;
    char *sec = g_100163a4;
    int edi = 1;
    if (CompileTargetsClr()) {
        BGIEnabled = ebx;
        if (!mod)
            return;
        do {
            tls_0.field_854 = *(int *)((char *)mod + 4);
            *(int *)((char *)mod + 0x398) &= 0x87ffffff;
            mod = *(void **)mod;
        } while (mod);
    } else {
        mod = 0;
    }
    int zero = 0;
    ebx = 4;
    g_103e7954 = zero;
    g_103e7958 = zero;
    g_103e795c = zero;
    g_103e7960 = ebx;
    g_103e7964 = zero;
    g_103e7968 = zero;
    g_103e796c = zero;
    g_103e7970 = ebx;
    g_103e7994 = 0x4a3;
    g_103e7998 = (int)getmem(ebx, 0x128c);
    unsigned int k1 = newkey();
    tagSYMBOL *s1 = newseg(g_10027f54, sec, k1, ebx, edi);
    g_103e7974 = (int)s1;
    ((char *)s1)[0x4b] = 0;
    *(int *)((char *)s1 + 0x43) = g_103e798c;
    unsigned int k2 = newkey();
    tagSYMBOL *s2 = newseg(g_10027f5c, sec, k2, ebx, edi);
    g_103e7978 = (int)s2;
    ((char *)s2)[0x4b] = 0;
    *(int *)((char *)s2 + 0x43) = g_103e7990;
    g_103e799c = edi;
}
