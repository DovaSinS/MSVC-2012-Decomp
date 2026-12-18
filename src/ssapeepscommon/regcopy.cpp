#include "ssa.h"

struct SsaUse { void *sym; Tuple *use; };
struct SsaDefUses { unsigned count; unsigned capacity; SsaUse *list; };

extern const unsigned long RegAttrib[];
extern __declspec(thread) SsaDefUses *tls_114cc;
extern __declspec(thread) char tls_dccc[0x100];
extern int g_103e7370, g_103e736c, g_103e7368;

int __fastcall get_tupleType(Tuple *);
int __fastcall EquivType(int, int);
int __fastcall MscCanResizeRegisterToSize(int, int);
int __fastcall MdmCanReplaceOperandWithReg(Tuple *, int);
int __fastcall PpDstUse(Tuple *, int);
int __fastcall PpSsaMdRegCopySubstWorthIt(Tuple *, Tuple *, int);
int __fastcall PpCanPropagateForward(Tuple *, Tuple *);
Tuple *__fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
int __fastcall PpSsaMdCanDelete(Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);

// Replace uses of a copied register with the destination register.
// @ 0x10074ed0 open other: reconstructed body is ~288 bytes shorter than the original; the use loop and cold compare block differ
int __fastcall PpSsaRegCopy(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (dst->next)
        return 0;
    int *flags = (int *)(tls_dccc + 0xe8);
    if (*flags & 0x4000000) {
        void *other = *(void **)(tls_dccc);
        if (other != *(void **)tls_dccc)
            return 0;
    }

    unsigned defNo = dst->field_14 >> 2;
    int result = 0;
    unsigned i = 0;
    for (; i < tls_114cc[defNo].count; ++i) {
        Tuple *sym = (Tuple *)tls_114cc[defNo].list[i].sym;
        Tuple *use = tls_114cc[defNo].list[i].use;
        if (sym->kind != 1 || !sym->reg || ((SsaRegister *)sym->reg)->kind != 1)
            continue;
        int type = sym->type;
        bool typeOk = (type == g_103e7370 || type == g_103e736c || type == g_103e7368);
        if (!typeOk) {
            unsigned cls = (unsigned)type >> 12 & 0x1f;
            if ((cls == 0xc || cls == 0xd || cls == 0xe) && ((unsigned short)type & 0xfff) <= 0x10)
                typeOk = true;
        }
        if (!typeOk)
            continue;
        int t2 = get_tupleType(t->src);
        bool t2Ok = (t2 == g_103e7370 || t2 == g_103e736c || t2 == g_103e7368);
        if (!t2Ok) {
            unsigned cls2 = (unsigned)t2 >> 12 & 0x1f;
            if ((cls2 == 0xc || cls2 == 0xd || cls2 == 0xe) && ((unsigned short)t2 & 0xfff) <= 0x10)
                t2Ok = true;
        }
        if (!t2Ok)
            continue;
        unsigned op = use->opcode;
        if (op == 0x529 || op == 0x577 || op == 0x52a || op == 0x53f || op == 0x540)
            continue;
        unsigned short symsz = sym->type & 0xfff;
        if (!MscCanResizeRegisterToSize(((SsaRegister *)sym->reg)->number & 0xfff, symsz))
            continue;
        if (!MdmCanReplaceOperandWithReg(use, ((SsaRegister *)sym->reg)->number))
            continue;
        unsigned short dstsz = dst->type & 0xfff;
        if ((symsz & 0xfff) > (dstsz & 0xfff))
            continue;
        if (PpDstUse(t, 0))
            continue;
        if (!PpSsaMdRegCopySubstWorthIt(use, sym, ((SsaRegister *)sym->reg)->number))
            continue;
        if (!PpCanPropagateForward((Tuple *)sym->reg, use))
            continue;
        PpSsaTupReplaceSrc(use, sym, (Tuple *)sym->reg);
        if (PpSsaMdCanDelete(t)) {
            *out = t->next;
            PpSsaTupRemove(t);
            result = 1;
        } else {
            result = 1;
        }
        break;
    }
    return result;
}
