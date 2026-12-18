// Opcode predicates in misc.obj.

// @ 0x101d6170 exact
int __fastcall MscOpcodeFaultsIfNot32ByteAligned(unsigned long op)
{
    if (op < 0x326 || (op > 0x327 && op != 0x32a && op != 0x338 && (op < 0x33a || op > 0x33b)))
        return 0;
    return 1;
}

// @ 0x101d5f30 exact
int __fastcall MscCorManagedMemAccessIntrin(unsigned short op)
{
    switch (op) {
    case 0x21a: case 0x21b: case 0x21c: case 0x21d: case 0x21e:
    case 0x608:
    case 0xba5: case 0xba6: case 0xba7:
    case 0xbad:
        return 1;
    default:
        return 0;
    }
}
