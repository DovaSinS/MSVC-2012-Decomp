// Interface subsystem initialisation: the two name tables it builds.
#include "internal.h"

struct tagSYMBOL;
struct tagSYMTAB;
enum tagMEMPOOL;

extern char *g_10016978;
extern char *g_10016984;
extern tagSYMTAB Symtab0;
extern tagSYMBOL *g_103e7a94;
extern tagSYMBOL *g_103e7a98;

tagSYMBOL *__fastcall newnametabwithname(char *name, tagSYMTAB *tab, unsigned a3,
                                         long a4, unsigned short a5, tagMEMPOOL pool,
                                         int a7, unsigned char a8, int a9, int a10, int a11);

// @ 0x100fbe80 open frame: both calls and all their arguments match byte for byte; the original additionally aligns its stack to eight bytes (push ebp/mov ebp,esp/and esp,-8/push ecx ... mov esp,ebp/pop ebp) and loads ecx just before each call, ten bytes more than this build.
void __fastcall ItfInit()
{
    g_103e7a94 = newnametabwithname(g_10016978, &Symtab0, 2, 8, 2, (tagMEMPOOL)4, 2, 0, 0, 1, 0);
    g_103e7a98 = newnametabwithname(g_10016984, &Symtab0, 2, 8, 2, (tagMEMPOOL)4, 2, 0, 0, 1, 0);
}
