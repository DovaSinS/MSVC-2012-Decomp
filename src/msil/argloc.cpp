// Small MSILObj helpers that pick an argument or local by its index.
#include "tuple.h"

struct tagCILMETASCOPE;

Tuple *__fastcall MSILGetArgSym(unsigned int n);
Tuple *__fastcall MSILGetLocSym(unsigned int n);

// @ 0x101fd480 exact
Tuple *__fastcall MSILGenArgNum0(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    return MSILGetArgSym(0);
}

// @ 0x101fd490 exact
Tuple *__fastcall MSILGenArgNum1(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    return MSILGetArgSym(1);
}

// @ 0x101fd4a0 exact
Tuple *__fastcall MSILGenArgNum2(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    return MSILGetArgSym(2);
}

// @ 0x101fd4b0 exact
Tuple *__fastcall MSILGenArgNum3(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    return MSILGetArgSym(3);
}

// @ 0x101fd940 exact
Tuple *__fastcall MSILGenLocNum0(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    return MSILGetLocSym(0);
}

// @ 0x101fd950 exact
Tuple *__fastcall MSILGenLocNum1(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    return MSILGetLocSym(1);
}

// @ 0x101fd960 exact
Tuple *__fastcall MSILGenLocNum2(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    return MSILGetLocSym(2);
}

// @ 0x101fd970 exact
Tuple *__fastcall MSILGenLocNum3(tagCILMETASCOPE *scope, unsigned char **a, unsigned int *b)
{
    return MSILGetLocSym(3);
}
