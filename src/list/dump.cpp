// build: /GS
#include "list.h"

extern int FWvmSafe;
extern int RTC_GZFlag;

extern "C" {
int __declspec(dllimport) __cdecl strcpy_s(char *dst, unsigned size, const char *src);
int __declspec(dllimport) __cdecl strcat_s(char *dst, unsigned size, const char *src);
}

extern char g_100176d0[];
extern char g_100176d4[];
extern char g_100284b4[];
extern char g_100284d0[];
extern char g_100284d4[];
extern char g_100284d8[];
extern char g_100284dc[];
extern char g_100284e0[];
extern char g_100284e4[];
extern char g_100284ec[];
extern char g_100284f0[];
extern char g_100284f4[];
extern char g_100284fc[];

// @ 0x101ce5d0 open
// regalloc: the compiler pushes esi later instead of in the prologue and orders two ternary branches differently.
// Stack layout, calls, imports and all other bytes match; 5 bytes and a few branch orders remain.
void LiDumpFuncOpts()
{
    char storage[0x38];
    char *buf = storage + 4;
    int (__cdecl *const append)(char *, unsigned, const char *) = strcat_s;
    LiStartComment();
    LiPrint(g_100284b4);
    strcpy_s(buf, 0x32, g_100176d0);
    if (tls_0.field_dcf4) {
        append(buf, 0x32, FWvmSafe ? g_100284d4 : g_100284d0);
        append(buf, 0x32, tls_0.field_dd08 ? g_100284d8 : g_100176d4);
        if (tls_0.field_dd04)
            append(buf, 0x32, g_100284dc);
        if (tls_0.field_dcf8)
            append(buf, 0x32, g_100284e0);
        if (tls_0.field_dcd4)
            append(buf, 0x32, g_100284e4);
        if (tls_0.field_dcd8)
            append(buf, 0x32, g_100284ec);
        if (tls_0.field_dcdc)
            append(buf, 0x32, g_100176d4);
        if (tls_0.field_dce0)
            append(buf, 0x32, g_100284f0);
        if (RTC_GZFlag)
            append(buf, 0x32, g_100284f4);
    }
    LiPrint(g_100284fc, buf);
}
