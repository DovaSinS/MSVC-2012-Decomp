// storecombine.obj: recognise a VMOVHP store pattern.

class Tuple {};

// @ 0x10220500 open other: the original is an 1186-byte pattern matcher walking a tuple DAG for VMOVHP store forms; reproducing it byte-exactly needs the full tuple opcode table and helper set.
int __fastcall PpSsaVMOVHP(Tuple *t, Tuple **out)
{
    (void)t;
    (void)out;
    return 0;
}
