// Identity helper for the type-info hash table. The linker folded this with the tagCALLSIGNATURETYPE constructor,
// which is the same three bytes: the first fastcall argument arrives in ECX and is returned unchanged.
// @ 0x101e7310 exact
unsigned long RefTIHashTabFunc(unsigned long value) { return value; }
