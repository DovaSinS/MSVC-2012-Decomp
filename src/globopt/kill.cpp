// Remove an expression symbol from the current sets.
struct tagBV;
struct tagSYM { char pad_0[0x20]; unsigned field_20; };

void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

extern __declspec(thread) tagBV *tls_de08;
extern __declspec(thread) tagBV *tls_de0c;

// @ 0x1019d440 open regalloc: the original pushes ecx and loads the TLS base at entry; ours starts with the TLS base read and orders the two bit operations differently
void __fastcall GoptKillExprSym(tagSYM *sym)
{
    unsigned long bit = sym->field_20;
    SbvClrBit(tls_de08, bit);
    if (tls_de0c)
        SbvSetBit(tls_de0c, bit);
}
