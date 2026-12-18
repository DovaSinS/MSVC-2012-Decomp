// Finalizing the split of a function into an outlinee and its parent.
#include "fleet/tuple_s062.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x3b];
    volatile unsigned long field_3b;    // bit 10 is "has an import name"
    char pad_3f[0x5c - 0x3f];
    unsigned long field_5c;             // stored as the scan mask
    char pad_60[0xb2 - 0x60];
    struct SymAux *field_b2;            // auxiliary flags for the outlinee
};

struct SymAux {
    char pad_0[0x41];
    unsigned char byte_41;
};

struct tagFUNC {
    tagSYMBOL *sym;                     // 0
    char pad_4[0xe4 - 4];
    union {
        unsigned long field_e4;         // 0xe4
        unsigned char byte_e4;
    };
    union {
        unsigned long field_e8;         // 0xe8
        unsigned char byte_e8;
    };
};
#pragma pack(pop)

struct OutlineTls {
    char pad_0[0xdd1c];
    int clear_dd1c;
    int clear_dd20;
};

extern __declspec(thread) OutlineTls tls_dd1c;

int __fastcall OtlScanFuncForAttribs(tagFUNC *a, tagFUNC *b, unsigned long mask, int flag);
tagSYMBOL *__fastcall get_nonimport(tagSYMBOL *s);
char *__fastcall und_namew(tagSYMBOL *s, int flag);
void warning(unsigned int level, int line, ...);

// @ 0x101de5b0 open schedule: the source is otherwise byte-identical; the original reserves a 12-byte frame (sub esp,0xc) instead of the build's push ecx, and keeps mov/shr/and for the import-name bit where the build folds it into a test
void __fastcall OtlFinalizeFuncSplit(tagFUNC *f, tagFUNC *other)
{
    // The original reserves three words of local scan state.
    volatile unsigned long spare0, spare1;
    tagSYMBOL *sym = f->sym;
    unsigned long mask = sym->field_5c;
    int flag = (f->byte_e4 & 0x80) || (f->byte_e8 & 0x38);

    if (OtlScanFuncForAttribs(other, f, mask, flag)) {
        if ((sym->field_5c & 0x2000) && (sym->field_5c & 0x40)) {
            void *name = ((sym->field_3b / 0x400) % 2)
                ? (void *)get_nonimport(sym)
                : (void *)und_namew(sym, 1);
            warning(4, 0x2ca, name);
        }
        sym->field_b2->byte_41 = 0;
        f->field_e4 &= 0xfa5f677f;
        f->field_e8 &= 0xfffcfec5;
        OtlScanFuncForAttribs(f, 0, mask, flag);
        if ((f->field_e4 & 0xa00000) == 0) {
            tls_dd1c.clear_dd1c = 0;
            tls_dd1c.clear_dd20 = 0;
        }
    }
}
