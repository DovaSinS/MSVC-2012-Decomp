// MSIL name construction and byte-code pre-pass.
#include "msil.h"

extern unsigned short g_1003be00[];
extern char g_1003beac[];
extern char g_1003beb8[];
extern void __fastcall assert(const unsigned short *, int);
extern int __cdecl sprintf_s(char *, unsigned int, const char *, ...);
extern void (__fastcall *g_opcode_handlers[])(tagCILMETASCOPE *, unsigned char **, unsigned int *);

// @ 0x101fce40 open
// other: original writes hex through MSIL_itoa_Hex into a caller buffer with a global counter.
void __fastcall MSILCreateNameFromSig(char *const out, unsigned long sig,
                                      const unsigned char *bytes, unsigned long len)
{
    if (!(g_103fba28 & 1)) {
        g_103fba28 |= 1;
        g_10304050 = 0;
    }
    unsigned short counter = g_10304050;
    char *p = out;
    for (unsigned i = 0; i < len; i++) {
        p += MSIL_itoa_Hex(p, bytes[i]);
    }
    counter++;
    g_10304050 = counter;
    *p = 0;
}

// @ 0x101fd070 open
// other: original calls sprintf_s with a format chosen by whether a prefix is present.
void __fastcall MSILCreateSymbolName(char *const out, unsigned long sig, char *prefix,
                                     char *suffix, const unsigned char *bytes, unsigned long len)
{
    unsigned int needed = 0x101f;
    if (prefix)
        sprintf_s(out, needed, g_1003beac, prefix, suffix);
    else
        sprintf_s(out, needed, g_1003beb8, suffix);
    MSILCreateNameFromSig(out + 0, sig, bytes, len);
}

// @ 0x101fa800 open
// other: original dispatches through three global tables based on the byte code value.
void __fastcall MSILByteCodesPrePass(tagCILMETASCOPE *scope, unsigned char *code, unsigned int count)
{
    while (count) {
        count--;
        unsigned char op = *code++;
        if (op == 0xfe) {
            count--;
            op = *code++;
            if (op >= 0x21) {
                assert(g_1003be00, 0x132d);
                return;
            }
            g_opcode_handlers[op](scope, &code, &count);
        } else {
            unsigned handler = g_opcode_handlers[op] != 0;
            if (!handler)
                assert(g_1003be00, 0x1327);
        }
    }
}
