// Process-map helpers in misc.obj.
#include "fleet/tuple_s057.h"

extern void *PchMap;                                // ?PchMap@@3PAUtagMAPENTRY@@A
extern void *PdbMap;
extern void *WinmdMap;
extern void *g_103e801c;
extern void *g_103e8030;
extern void *g_103e8034;

extern void __fastcall sub_101d61a0(void *list, void *map, int dead);

// @ 0x101d62e0 open other: the original reserves a stack slot with push/pop ecx and passes an uninitialised dead argument; the build passes a clean literal
void __fastcall MscProcessPchMap() { sub_101d61a0(g_103e801c, PchMap, 0); }

// @ 0x101d6300 open other: the original reserves a stack slot with push/pop ecx and passes an uninitialised dead argument
void __fastcall MscProcessPdbMap() { sub_101d61a0(g_103e8030, PdbMap, 0); }

// @ 0x101d6320 open other: the original reserves a stack slot with push/pop ecx and passes an uninitialised dead argument
void __fastcall MscProcessWinmdMap() { sub_101d61a0(g_103e8034, WinmdMap, 0); }
