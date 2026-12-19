// build: /Oi /Zc:wchar_t-
#include <string.h>
__declspec(noreturn) void __cdecl fatal(int, ...);

// @ 0x100f98f0 forced 0,1,2,3,5,6/4
void check_filename(unsigned short *name, unsigned)
{
    if (name && wcslen(name) >= 260) {
        name[259] = 0;
        fatal(81, name, 260);
    }
}
