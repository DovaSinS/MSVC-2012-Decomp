// build: /O2
// Saving register-argument information into the caller's array.
extern const unsigned long RegAttrib[];

// One of the 0x64-byte slots of the register table.
struct RegTableEntry {
    unsigned char field_0[9];
    unsigned char used;
    unsigned char field_a[90];
};
extern __declspec(thread) RegTableEntry *tls_113f4;

struct tagSYM {
    unsigned char field_0[0x20];
    int field_20;
};
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *sym, int n);

// @ 0x1006caa0 open 76% layout: profiled placement of the two rare store blocks; induction variables stay in edi/ebx
void __fastcall MdmRegArgInfoSave(unsigned long *regs)
{
    int count = 0;

    for (int i = 320; i <= 335; i++) {
        if ((RegAttrib[i] & 3) == 1) {
            tagSYM *sym = MscGetCorrespondingXMMRegister((tagSYM *)(tls_113f4 + i), 1);
            int reg = sym->field_20;
            if (tls_113f4[reg].used & 0x10)
                regs[count++] = reg;
        }
    }

    for (int i = 1; i <= 16; i++) {
        if ((RegAttrib[i] & 3) == 1) {
            if (tls_113f4[i].used & 0x10)
                regs[count++] = i;
        }
    }
    regs[count] = 0;
}
