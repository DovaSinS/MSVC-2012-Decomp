// Setting up the global registers named by a bit vector.
struct tagSYM;
struct tagBV {
    int field_0;
    unsigned char field_4;
    char pad_5[7];
    int field_c;
    tagSYM *field_10;
    int field_14;
};

struct tagSYM {
    tagSYM *field_0;
    tagBV *field_4;
    char pad_8[0x2c];
    int field_34;
    tagBV *field_38;
};

struct tagThreadState8 {
    char pad_0[0xdf94];
    tagSYM **symbols;                           // 0xdf94
};

extern __declspec(thread) tagThreadState8 tls_8;

unsigned long __fastcall SbvNext(tagBV *bv);
unsigned long __fastcall SbvFirstBitCommon(tagBV *a, tagBV *b);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
char *__fastcall getmem(unsigned int size, unsigned int count);
enum tagMEMPOOL { MEMPOOL_9 = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

// @ 0x10053a80 open regalloc: same statements and calls, but the original holds sym in ebx, the running index in edi and the bit vector walker in esi, with three stack locals at -4/-8/-0xc; ours keeps the index in ebx and sym in esi and spills an extra local
tagSYM *__fastcall SetUpSyms(tagSYM *sym, tagBV *bv, tagBV *bv2, int *out)
{
    int cur = *out;
    unsigned long i = SbvNext(bv);
    tagSYM *s = 0;
    unsigned long bit = 0;
    tagThreadState8 *ts = 0;
    if (i != (unsigned long)-1) {
        ts = &tls_8;
        s = ts->symbols[i];
        s->field_34 = (int)sym;
        if (sym)
            sym->field_38->field_10 = s;
        s->field_38->field_10 = 0;
        if (bv2->field_0) {
            tagSYM *first = (tagSYM *)s->field_38->field_c;
            if (first) {
                bit = SbvFirstBitCommon((tagBV *)first->field_4, bv2);
                if (bit != (unsigned long)-1) {
                    s->field_38->field_14 = bit;
                    i = SbvNext(0);
                    if (i != (unsigned long)-1) {
                        tagSYM *next = *(tagSYM **)i;
                        if (next) {
                            SbvSetBit(bv2, cur);
                            tagSYM *created = (tagSYM *)getmem(8, 8);
                            tagBV *nbv = BvAllocPbv(MEMPOOL_9);
                            nbv->field_4 = 9;
                            created->field_4 = nbv;
                            SbvSetBit(nbv, cur);
                            tagBV *bc = s->field_38;
                            created->field_0 = (tagSYM *)bc->field_c;
                            bc->field_c = (int)created;
                            bc->field_14 = cur;
                            ++cur;
                        }
                    }
                }
            }
        }
    }
    *out = cur;
    return s;
}
