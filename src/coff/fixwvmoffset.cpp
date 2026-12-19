// Emits a COFF WVM offset fixup for a symbol.
struct tagSYMBOL {
    char pad_00[0x34];
    unsigned char cls;     // 0x34
};

struct Tls850 {
    char pad_00[0x398];
    unsigned char flags;   // 0x398
};

extern __declspec(thread) Tls850 *tls_850;

void __fastcall coff_fixup(unsigned long off, tagSYMBOL *sym, unsigned short type);

extern __declspec(thread) char tls_8[];

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tls_850) &State_850()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(decltype(tls_850) *)(state + 0x848);
}

// @ 0x100c4ad0 open 60% frame: whole body; original drops unused param under LTCG, uses branchless neg/sbb for type (1 or 13), and reserves a push ecx slot
void __fastcall coff_fixWvmoffset(unsigned long off, tagSYMBOL *sym, tagSYMBOL *sym2, tagSYMBOL *sym3, int flag)
{
    unsigned short type = 1;
    (void)off;
    (void)sym2;
    (void)flag;
    if (!sym3 && sym->cls == 4 && (State_850()->flags & 1))
        type = 13;
    coff_fixup(0, sym, type);
}
