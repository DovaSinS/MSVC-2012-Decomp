// Formatting a symbol's type information for diagnostics.
#include "mod.h"

// The format strings live in read-only data at these addresses; their text is
// not needed to identify them, so they are named by address.
extern char g_10028b00[], g_10028b30[], g_10028b48[];
extern char g_10028b6c[], g_10028b78[], g_10028b9c[];
extern char g_10028bc8[], g_10028be0[], g_10028bec[], g_10028bf4[];
extern char g_10028c04[], g_10028c38[], g_10028c54[], g_10028c74[];
extern char g_10028c90[], g_10028cb4[], g_10028cec[], g_10028d00[];
extern char g_10028d10[], g_10028d28[], g_10028d34[], g_10028d44[];
extern char g_10028d64[], g_10028d88[], g_10028d94[], g_10028dbc[];
extern char g_10028dc8[], g_10028df0[], g_10028e00[], g_10028e24[];
extern char g_10028e34[], g_10028e44[], g_10028e54[], g_10028e64[];
extern char g_10028e74[];

extern "C" int __cdecl swprintf_s(unsigned short *, size_t, const char *, ...);

// @ 0x101d73f0 open other: the switch over TypeInfo uses a jump table whose cases and the text of the ~30 format strings in read-only data are needed; the outline below is the part that is known from the disassembly.
void ModFormatSsrTypeInfo(unsigned short *out, unsigned count, tagSYMBOL *sym)
{
    int type = sym->type;
    unsigned info = sym->typeInfo & 0x1f;
    unsigned flags = sym->flags42;
    unsigned short *p = out;
    int left = 0x40;

    if ((flags >> 5) & 1) {
        if (!(info < 0x11 || info == 0x12 || info == 0x13 ||
              (info >= 0x14 && info <= 0x16))) {
            // The width is a shift of the low nibble of flags42 >> 1.
            unsigned width = 1u << ((flags >> 1) & 0xf);
            int n = swprintf_s(p, left, g_10028b00, width);
            p += n * 2;
            left -= n;
        }
    }
    if (sym->flags3f & 1) {
        int n = swprintf_s(p, left, g_10028b30);
        p += n * 2;
        left -= n;
    }
    if ((sym->flags3f >> 6) & 1) {
        swprintf_s(p, left, g_10028b48, type);
        return;
    }
    if ((sym->flags3f >> 5) & 1) {
        if (!type) {
            swprintf_s(p, left, g_10028b6c);
            return;
        }
        swprintf_s(p, left, g_10028b78, type);
        return;
    }
    swprintf_s(p, left, g_10028b9c, type);
}
