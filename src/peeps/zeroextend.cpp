// Zero-extension peephole opcode selection.

// @ 0x1019bf80 forced 0,1,3,2,4,5
unsigned long __fastcall PpZeroExtendPeepGetOpCode(int kind)
{
    switch (kind) {
    case 1:
        return 0x160;
    case 2:
        return 0x162;
    default:
        return 0x161;
    }
}
