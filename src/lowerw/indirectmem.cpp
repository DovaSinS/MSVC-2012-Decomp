// Lowering of an indirect load/store instruction.
class TupleType {
public:
    unsigned bits;
    int GetIndex() const;
};
class Tuple;

void __fastcall WvmMakeUnaligned(TupleType, int);
Tuple *__fastcall WvmMakeInstr(unsigned, TupleType);
extern "C" unsigned __int64 __fastcall allshl(unsigned __int64, unsigned char);
extern "C" unsigned g_103f9a70[], g_103f9bc0[];
extern "C" void *g_103f99c4;

// @ 0x101830b0 open regalloc: the original keeps the flag in ESI and homes the by-value TupleType with
// `push ecx; mov edx,esp; mov [edx],eax`; plain source either omits the prologue slot or spills the mask's
// high half into it. The rare block at 0x102c7cfe is moved away, so the block order needs proving as well.
Tuple *__fastcall WvmMakeIndirLoadStore(TupleType type, unsigned char flag, int byref, int selector)
{
    unsigned char shift = (unsigned char)(flag - 1);
    unsigned __int64 m = (unsigned __int64)1 << shift;
    WvmMakeUnaligned(type, (int)m);
    if (byref) {
        unsigned btval = (unsigned)(unsigned long)g_103f99c4;
        TupleType bt = *(TupleType *)&btval;
        WvmMakeInstr(0x6aa, bt);
    }
    int idx = type.GetIndex();
    unsigned op = selector ? g_103f9a70[idx] : g_103f9bc0[idx];
    return WvmMakeInstr(op, type);
}
