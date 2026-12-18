// Decide whether a function's prologue/epilogue may be shrink-wrapped.
template <class T, class Policy> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
#define FWvmSafe (FWvmSafe.value)
struct tagFUNC;

struct ShrinkTls {
    char gap_dcf4[0xdcf4];
    int field_dcf4;                                 // +0xdcf4
    char gap_dd08[0xdd08 - 0xdcf4 - 4];
    int field_dd08;                                 // +0xdd08
    char gap_1073c[0x1073c - 0xdd08 - 4];
    int field_1073c;                                // +0x1073c
};
extern __declspec(thread) ShrinkTls tls_0;

struct ShrinkFunc {
    char gap_5c[0x5c];
    unsigned char byte_5c;                          // +0x5c
    char gap_e4[0xe4 - 0x5c - 1];
    unsigned flags_e4;                              // +0xe4
    unsigned flags_e8;                              // +0xe8
};

// @ 0x10178310 open regalloc: flags e4/e8 land in esi/eax instead of eax/esi, and the two final returns are merged into arithmetic
int __fastcall MdmCanShrinkWrap(tagFUNC *f)
{
    if (tls_0.field_dcf4) {
        if (!FWvmSafe && tls_0.field_dd08) {
            ShrinkFunc *fn = (ShrinkFunc *)f;
            unsigned a = fn->flags_e4;
            if (!(a & 0x4000000)) {
                unsigned b = fn->flags_e8;
                if (!(b & 0x60100) && !(a & 0xa81800) && !(fn->byte_5c & 1)
                    && tls_0.field_1073c != 1) {
                    if (b & 0x2000000)
                        return 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}
