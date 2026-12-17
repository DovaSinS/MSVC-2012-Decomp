// Opcode predicates in misc.obj.

// @ 0x101d6170 exact
int __fastcall MscOpcodeFaultsIfNot32ByteAligned(unsigned long op)
{
    if (op < 0x326 || (op > 0x327 && op != 0x32a && op != 0x338 && (op < 0x33a || op > 0x33b)))
        return 0;
    return 1;
}

// @ 0x101d5f30 open layout: the jle for 0xba4 goes to the continuation of the test instead of the shared return-0 block
int __fastcall MscCorManagedMemAccessIntrin(unsigned short op)
{
    int o = op;
    if (o < 0x21a || (o > 0x21e && o != 0x608 && (o <= 0xba4 || o > 0xba7) && o != 0xbad))
        return 0;
    return 1;
}
