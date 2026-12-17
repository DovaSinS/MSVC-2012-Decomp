// MSIL procedure reading and byte-to-tuple decoding (msil.obj).
#include "../include/tuple.h"

struct tagCILMETASCOPE;
struct tagFUNC;
struct tagMOD;
struct tagSYMBOL;
struct tagCOMEHMARKER;
struct COMLINEINFO;

// @ 0x101ffbc0 open other: 1952-byte MSILReadProc; module/function/local-symbol struct layouts unknown
tagFUNC * __fastcall MSILReadProc(tagMOD *mod, tagSYMBOL *sym) { return 0; }

// @ 0x101fa890 open other: 5558-byte MSILBytesToTuples; opcode dispatch tables and many MSIL lowering helpers unknown
void __fastcall MSILBytesToTuples(tagCILMETASCOPE *scope, tagFUNC *func, unsigned char *bytes, unsigned int count,
                                  unsigned long flags, tagCOMEHMARKER *markers, COMLINEINFO *lines, unsigned int lineCount) { }
