// Fixups for 64-bit machine code: the 32-bit image-relative kind.
struct tagSYMBOL;
unsigned short __fastcall coff_GetFixOffsetType(tagSYMBOL *, unsigned short);

class DATABUF {
public:
    void __thiscall FixX8664Offset32nb(unsigned long a, tagSYMBOL *sym);
    void __thiscall Fixup(unsigned long a, tagSYMBOL *sym, unsigned short t);
};

// @ 0x100c40e0 exact
void __thiscall DATABUF::FixX8664Offset32nb(unsigned long a, tagSYMBOL *sym)
{
    unsigned short t = coff_GetFixOffsetType(sym, 3);
    Fixup(a, sym, t);
}
