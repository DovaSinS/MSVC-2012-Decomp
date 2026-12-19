// build: /GS
#include <stdio.h>

struct tagSYMBOL;
#pragma pack(push, 1)
union _IMAGE_AUX_SYMBOL {
    struct {
        unsigned char kind, reserved;
        unsigned long symbolIndex;
    } token;
    unsigned char bytes[18];
};
#pragma pack(pop)
unsigned long CoffEmitSymbol(char *, long, unsigned char, unsigned long, unsigned short, tagSYMBOL *);
unsigned long CoffEmitSymAndAux(char *, long, unsigned char, unsigned long, unsigned short,
                               _IMAGE_AUX_SYMBOL **, tagSYMBOL *);
void RemoveOrPatchReloc(tagSYMBOL *, unsigned long, int, int);

// @ 0x101ae070 exact
unsigned long CoffEmitTokenRef(tagSYMBOL *sym, unsigned long token, unsigned short type, unsigned char)
{
    char name[100];
    sprintf_s(name, sizeof(name), "%08X", token);
    unsigned long index = CoffEmitSymbol(name, 0, 0x6b, 0, type, sym);
    if (sym)
        RemoveOrPatchReloc(sym, index, 1, 1);
    return index;
}

// @ 0x101ae4f0 forced 0,1,3,4,5/2
unsigned long CoffEmitTokenDef(tagSYMBOL *sym, long section, unsigned long token,
                               unsigned long value, unsigned short type, unsigned long target)
{
    // The definition frame has eight more bytes above the name than the
    // reference frame, but the formatter still receives a limit of 100.
    char name[108];
    sprintf_s(name, 100, "%08X", token);
    unsigned long index;
    if (target) {
        _IMAGE_AUX_SYMBOL *aux;
        index = CoffEmitSymAndAux(name, section, 0x6b, value, type, &aux, sym);
        _IMAGE_AUX_SYMBOL *record = aux;
        record->token.kind = 1;
        record->token.symbolIndex = target;
    } else {
        index = CoffEmitSymbol(name, section, 0x6b, value, type, sym);
    }
    if (sym)
        RemoveOrPatchReloc(sym, index, 1, 1);
    return index;
}
