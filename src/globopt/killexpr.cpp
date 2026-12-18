// Killing the expressions that depend on a symbol.
#include "globopt.h"

struct tagBV;
extern void __fastcall SbvMinus(tagBV *dst, tagBV *src);
extern void __fastcall SbvOr(tagBV *dst, tagBV *src);
extern void __fastcall GoptKillExpr(tagSYM *a, tagSYM *b);

extern __declspec(thread) unsigned char tls_0[0xdf00];

// @ 0x10055e90 open frame: the original aligns esp to 8 and loads fs:[2Ch] before __tls_index; the build omits the alignment
void __fastcall GoptKillExpr(tagSYM *a, tagSYM *b)
{
    unsigned *f50 = (unsigned *)((char *)a + 0x50);
    void *f48 = *(void **)((char *)a + 0x48);
    if (*f50 != *(unsigned *)&tls_0[0xde4c]) {
        if (f48) {
            SbvMinus(*(tagBV **)&tls_0[0xde08], (tagBV *)f48);
            if (*(tagBV **)&tls_0[0xde0c])
                SbvOr(*(tagBV **)&tls_0[0xde0c], (tagBV *)f48);
        }
        *f50 = *(unsigned *)&tls_0[0xde4c];
    }
    tagSYM *alias = (tagSYM *)a->field_c;
    if (alias == b || !alias)
        return;
    if (alias == a) {
        alias = (tagSYM *)a->field_10;
        if (!alias)
            return;
    } else {
        if ((int)a->field_24 + (int)a->field_28 >= (int)alias->field_28 ||
            (int)alias->field_24 + (int)alias->field_28 >= (int)a->field_28)
            return;
        GoptKillExpr(alias, b);
        return;
    }
    if ((int)a->field_24 + (int)a->field_28 >= (int)alias->field_28 ||
        (int)alias->field_24 + (int)alias->field_28 >= (int)a->field_28)
        return;
    GoptKillExpr(alias, b);
}
