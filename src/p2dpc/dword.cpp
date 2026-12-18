class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class DPCCodeEmitter {
protected:
    static int UseDwordType(TupleType t);
};

// @ 0x10237930 open regalloc: the original keeps the result in edx and the type bits in ecx; this build swaps them
int DPCCodeEmitter::UseDwordType(TupleType t)
{
    unsigned base = t.BaseType();
    int result = 1;
    if (base == 6 || base == 7) {
        result = 0;
    } else {
        unsigned short low = (unsigned short)(t.bits & 0xfff);
        unsigned short one = 1;
        if (low != 4 && low != 0 && low != one &&
            t.bits != 0x3004 && t.bits != 0x3008 && t.bits != 0x1008 && t.bits != 0x2008)
            result = 0;
    }
    return result;
}
