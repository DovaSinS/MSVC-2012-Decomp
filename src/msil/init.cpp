// MSIL module initialisation and global variable creation (msil.obj).
#include "../include/tuple.h"

struct tagCILMETASCOPE;
struct tagFUNC;
struct tagMOD;
struct tagSYMBOL;

// @ 0x101fd200 open other: 626-byte MSILFixMkRefAny; CIL scope/symbol struct layout and rewrite helpers unknown
void __fastcall MSILFixMkRefAny(tagFUNC *func) { }

// @ 0x101fc9a0 open other: 1182-byte MSILCreateGlobalVars; module/segment/init struct layouts unknown
void __fastcall MSILCreateGlobalVars(tagMOD *mod) { }

// @ 0x101fdc80 open other: 1608-byte MSILInit; PE/CLI header layouts and Win32 import thunks unknown
void __fastcall MSILInit(tagMOD *mod, unsigned short *filename, tagSYMBOL **syms, unsigned short count) { }
