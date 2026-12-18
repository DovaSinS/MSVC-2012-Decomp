// Filling the reference/instruction opcode tables from the metadata table.
extern unsigned char *g_10004415;
extern unsigned char WvmInstrEncodeRef[];
extern unsigned char g_102fa921[];
extern unsigned char g_102fa922[];
extern unsigned char WvmInstrEncodeStd[];
extern unsigned char g_102fa4f1[];
extern unsigned char g_102fa4f2[];

// @ 0x10197490 open schedule: the original saves ESI before loading the table pointer; ours loads the pointer first
void __fastcall WvmSetReferenceOpcodes()
{
    int i = 0x126;
    unsigned char *p = g_10004415;
    do {
        int index = (*(int *)(p - 5) - 0x5bb) * 3;
        WvmInstrEncodeRef[index] = p[-1];
        g_102fa921[index] = p[0];
        g_102fa922[index] = p[1];
        WvmInstrEncodeStd[index] = p[2];
        g_102fa4f1[index] = p[3];
        g_102fa4f2[index] = p[4];
        p += 0xc;
    } while (--i);
}
