// Mapping an intrinsic number to the signature of its result.
#include "tuple.h"

struct tagCORSIG;
struct tagMOD {
    unsigned token;
};
extern tagMOD *g_1001a850;
extern int tls_index;

tagCORSIG *__fastcall WvmGetTypeFromNewArray(Tuple *t);
tagCORSIG *__fastcall WvmGetCorsigFromSymbol(tagSYMBOL *sym);
tagCORSIG *__fastcall WvmGetTypeSigSrc(Tuple *t);
char *__fastcall getmem(unsigned pool, unsigned size);
unsigned __fastcall IMetaClassToken(tagMOD *mod);
tagCORSIG *__fastcall IMetaMakeValueTypeOrClassSig(unsigned token, tagMOD *mod);

// @ 0x101b4550 open other: a 295-byte profile-driven switch with a cold area and metadata lookups; not reduced to source
tagCORSIG *__fastcall WvmGetTypeSigIntrinsic(Tuple *t, int unused)
{
    (void)unused;
    unsigned id = t->intrinNum;
    if (id < 0x17a)
        return 0;
    if (id == 0x17a) {
        char *mem = getmem(5, 0);
        mem[4] = 0xe;
        *(int *)mem = 1;
        return (tagCORSIG *)mem;
    }
    if (id == 0x17b) {
        char *mem = getmem(9, 0);
        int *tls = *(int **)(*(char **)tls_index + 0x2c);
        tagMOD *mod = (tagMOD *)((char *)tls + 0x848 + 0x2f4);
        unsigned token = IMetaClassToken(mod);
        return IMetaMakeValueTypeOrClassSig(token, g_1001a850);
    }
    if (id == 0x17c)
        return WvmGetTypeFromNewArray(t);
    if (id == 0x219 || id == 0x21d)
        return WvmGetCorsigFromSymbol((tagSYMBOL *)t->sym);
    if (id == 0x21b) {
        tagSYMBOL *sym = (tagSYMBOL *)((Tuple *)t->src->dst->sym);
        if (sym && (((unsigned char *)sym)[0xc] & 3) == 2)
            return WvmGetCorsigFromSymbol(sym);
        return 0;
    }
    if (id == 0x21e) {
        tagSYMBOL *sym = (tagSYMBOL *)((Tuple *)t->src->dst->sym);
        if (sym && ((unsigned char *)sym)[0xc] == 3)
            return WvmGetCorsigFromSymbol((tagSYMBOL *)((char *)sym + 0x24));
        return 0;
    }
    if (id == 0x21f) {
        tagCORSIG *sig = WvmGetTypeSigSrc((Tuple *)t->src);
        return sig;
    }
    return 0;
}
