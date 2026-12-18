// Frame-register and register-argument bookkeeping.

struct RegSym {
    char pad_0[0x20];
    int reg;                       // 0x20
};
struct tagFUNC {
    char pad_0[0x58];
    int field_58;                  // 0x58
    char pad_5c[0x74 - 0x5c];
    RegSym *frameReg1;             // 0x74
    char pad_78[4];
    RegSym *frameReg2;             // 0x7c
    char pad_80[0xe8 - 0x80];
    int field_e8;                  // 0xe8
};

int __fastcall MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg);

extern const unsigned long RegAttrib[];
char *__fastcall getmem(unsigned pool, unsigned size);

unsigned long *__fastcall MdmRegArgInfoAlloc();

struct MdmTlsState {
    char pad_0[0x113f4];
    char *temp;                    // 0x113f4
};
extern __declspec(thread) MdmTlsState tls_0;

void __fastcall MdmRegArgInfoClear();

// @ 0x101aa4d0 open regalloc: the original keeps an index in ecx and reloads it into esi with mov esi,[edi+ecx*4]; the build strength-reduces the index into a moving edi and loses the xor ecx,ecx and the trailing jmp
void __fastcall MdmRegArgInfoRestore(unsigned long *regs)
{
    MdmRegArgInfoClear();
    int i = 0;
    unsigned reg = regs[0];
    if (reg) {
        char *temp = tls_0.temp;
        do {
            temp[reg * 0x64 + 9] |= 0x10;
            ++i;
            reg = regs[i];
        } while (reg);
    }
}
