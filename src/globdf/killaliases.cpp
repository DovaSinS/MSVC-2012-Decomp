// Global data-flow: kill the bit vectors for symbols that may alias this one.
struct tagSYM { char pad_0[0xc]; void *field_c; };

struct SymRef {
    char pad_0[4];
    void *field_4;
    char pad_8[0x20];
    unsigned field_28;
};
struct AliasEntry {
    AliasEntry *next;
    void *key;
    char pad_8[4];
    int symIndex;
};

struct tagBV;
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);

extern __declspec(thread) unsigned char tls_0[0xdf00];
#define DD64 (*(tagBV **)(tls_0 + 0xdd64))
#define DD68 (*(tagBV **)(tls_0 + 0xdd68))
#define DD6C (*(tagBV **)(tls_0 + 0xdd6c))
#define HASH(i) (*(AliasEntry **)(tls_0 + 0x858 + (i) * 4))
#define SYMTABLE (*(void ***)(tls_0 + 0xe294))

// @ 0x1018f8a0 open regalloc: the original keeps the key in edx and the hash bucket in eax, pushes ecx in the prologue, and calls (not jumps to) SbvMinus before the epilogue; this build swaps the two registers and tail-calls
void __fastcall GdfKillAliasesSym(tagSYM *sym)
{
    void *key = ((SymRef *)sym->field_c)->field_4;
    unsigned hash = ((SymRef *)key)->field_28 & 0x3ff;
    AliasEntry *e = HASH(hash);
    while (e) {
        if (e->key == key)
            break;
        e = e->next;
    }
    if (!e)
        return;
    void *bv = SYMTABLE[e->symIndex];
    SbvOr(DD6C, (tagBV *)bv);
    SbvOr(DD68, (tagBV *)bv);
    SbvMinus(DD64, (tagBV *)bv);
}
