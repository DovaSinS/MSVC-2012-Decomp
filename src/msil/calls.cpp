// MSIL lowering: call sites and comparisons (msil.obj).
// Public names are known; the CIL scope/callsite structures and the callees' exact signatures are not in the
// public symbol data, so the bodies cannot yet be written as C++.
#include "../include/tuple.h"

struct tagCILMETASCOPE;
struct tagFUNC;
struct tagMOD;
struct tagSYMBOL;
struct tagCOMEHMARKER;
struct COMLINEINFO;

// @ 0x101ff160 open other: 577-byte call lowering; CIL scope/callsite struct layout and ~11 callees unknown
Tuple * __fastcall MSILLoweredCall(unsigned long opcode, tagCILMETASCOPE *scope, Tuple *arg1, Tuple *arg2, tagFUNC *func) { return 0; }

// @ 0x101fbe50 open other: 629-byte MSILCall; CIL call-site/signature struct layout and ~12 callees unknown
Tuple * __fastcall MSILCall(tagCILMETASCOPE *scope, Tuple *a, Tuple *b, Tuple *c, int d, int e, int f, tagFUNC *g, int h) { return 0; }

// @ 0x101fc1d0 open type: 790-byte MSILCmp; type-arithmetic result struct and conversion helpers unknown
Tuple * __fastcall MSILCmp(Tuple *a, unsigned char b, Tuple *c, int d, tagFUNC *e) { return 0; }
