#include "ssa.h"

extern __declspec(thread) unsigned *tls_ec38;
extern unsigned g_103fa2d0;

void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
int __fastcall HasVolatile(Tuple *);
Tuple *__fastcall UseLeaf(Tuple *);
void __fastcall SzoRetypeLeaf(Tuple *, unsigned, int *);
void __fastcall ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
void __fastcall ReplaceSrcVolatile(Tuple *, Tuple *, Tuple *, int);
void __fastcall Free(Tuple *);

// Replace every use of one tuple by another and free the old source.  The
// leaf retyping and the volatile-source path keep the type and side-effect
// information consistent before the replacement.
// @ 0x10062270 open layout: the original moves the opcode-0x248/0x316 and HasVolatile paths into a cold piece; the build keeps them inline
void __fastcall PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *nw)
{
    SsaRemoveAllUses(t);
    unsigned op = t->opcode;
    int volatileOld = 0;
    if (op != 0x248 && op != 0x316) {
        if (((old->type ^ nw->type) & 0xfff) != 0) {
            if (tls_ec38[0])
                volatileOld = HasVolatile(nw) != 0;
            if (!volatileOld) {
                unsigned k = nw->kind;
                if (((1u << k) & 0x60) != 0)
                    volatileOld = 1;
            }
        }
        int volatileNew = 0;
        if (!volatileOld) {
            volatileNew = HasVolatile(old) != 0;
            if (!volatileNew) {
                unsigned k = old->kind;
                if (((1u << k) & 0x60) != 0)
                    volatileNew = 1;
            }
        }
        if (volatileOld == volatileNew) {
            ReplaceAndUnlinkSrc(t, old, nw);
            Free(old);
            SsaAddAllUses(t);
            return;
        }
        if (volatileOld) {
            ReplaceSrcVolatile(t, old, nw, volatileNew);
            SsaAddAllUses(t);
            return;
        }
    }

    Tuple *src = old;
    if (old->kind != 7) {
        src = UseLeaf(old);
        src->block = (void *)((unsigned)src->block & ~0x40);
        if (nw->kind != 1) {
            int v = (int)nw->type;
            SzoRetypeLeaf(src, v, &v);
        }
    }
    if (src->src) {
        if (HasVolatile(src->src))
            volatileOld = 1;
    }
    if (nw->src && nw->src->reg && nw->src->reg->kind == 1) {
        int shift = nw->src->reg->field_0[0];
        volatileOld = (int)nw->src->reg->number >> shift;
    }
    (void)g_103fa2d0;
    ReplaceAndUnlinkSrc(t, old, nw);
    Free(old);
    SsaAddAllUses(t);
}
