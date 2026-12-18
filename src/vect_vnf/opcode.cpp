// Vector opcode table helpers.
class VectorOpcodeTable {
public:
    static unsigned long __fastcall HasOpcode(unsigned short op);
    static unsigned long __fastcall GetOpcode(unsigned short op);
};

// @ 0x10177630 exact
unsigned long __fastcall VectorOpcodeTable::HasOpcode(unsigned short op)
{
    return GetOpcode(op) != 0x4f6;
}
