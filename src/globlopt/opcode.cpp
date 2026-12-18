// Opcode translation for the loop optimiser.
// @ 0x1015e3c0 open layout: the original decides the opcode with a subtraction chain and places the default blocks in a different order; this build uses a nested switch, so the instructions and block placement differ
unsigned long LoptTranslateOpcode(unsigned long op)
{
    unsigned long result = 0x539;
    if (op > 0x539) {
        switch (op) {
        case 0x53a: return 0x52d;
        case 0x53b: return 0x52e;
        default: return 0x514;
        }
    }
    if (op == 0x539)
        return 0x52c;
    switch (op) {
    case 0x514: return 0x53c;
    case 0x52c: return 0x539;
    case 0x52d: return 0x53a;
    default: break;
    }
    result += 2;
    return result;
}
