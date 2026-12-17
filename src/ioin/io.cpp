// Reading numbers and strings from an IL map.
struct tagILMAP {
    unsigned char *p;               // 0x00  the read cursor
};

extern "C" __declspec(dllimport) int *__cdecl _errno(void);

short __fastcall shread(tagILMAP *);
__declspec(noreturn) void __fastcall assert(char const *, short);
#define CHECK(e) ((e) ? (void)0 : assert(#e, 0x161))
unsigned short *__fastcall __NMSG_TEXT(unsigned);
__declspec(noreturn) void __fastcall io_fatal(int, unsigned short *, unsigned short *);

// @ 0x101edf90 exact
short __fastcall lsskip(tagILMAP *map)
{
    short n = (short)shread(map);
    for (short i = 0; i < n; ++i)
        ++map->p;
    return n;
}

// @ 0x101ede70 exact
__declspec(noreturn) void __fastcall ilmap_error(unsigned short *msg, unsigned code)
{
    unsigned err;
    switch (code) {
    case 2:
    case 3:
        err = 2;
        break;
    case 8:
    case 14:
        err = 0xc;
        break;
    default:
        err = 0xd;
        break;
    }
    *_errno() = (int)err;
    io_fatal(0x53, __NMSG_TEXT(0xd3), msg);
}

// @ 0x101edf30 open regalloc: the original keeps the map in ebx and the length in edi/esi, this build swaps those
// registers; the assert string is g_1001a6b8, whose contents are not in the public tables
short __fastcall lsread(tagILMAP *map, char *buf, int)
{
    short n = (short)shread(map);
    CHECK(n <= 0x1020);
    for (short i = 0; i < n; ++i)
        *buf++ = (char)*map->p++;
    return n;
}

// @ 0x101edeb0 open regalloc: the original keeps the map in esi and the read cursor in edx, this build swaps them;
// the last two byte stores are scheduled differently
__int64 __fastcall int64read_return(tagILMAP *map)
{
    __int64 result = 0;
    unsigned char c = *map->p++;
    if (c != 0x80) {
        result = (signed char)c;
    } else {
        ((unsigned char *)&result)[0] = *map->p++;
        ((unsigned char *)&result)[1] = *map->p++;
        ((unsigned char *)&result)[2] = *map->p++;
        ((unsigned char *)&result)[3] = *map->p++;
        ((unsigned char *)&result)[4] = *map->p++;
        ((unsigned char *)&result)[5] = *map->p++;
        ((unsigned char *)&result)[6] = *map->p++;
        ((unsigned char *)&result)[7] = *map->p++;
    }
    return result;
}
