// cap.obj: insert probe calls into a function.

struct tagFUNC {};

// @ 0x10223120 open other: the original is a 566-byte pass walking the function's blocks and inserting probes; reproducing it byte-exactly needs the full function and graph layouts.
void __fastcall CapInsertProbes(tagFUNC *func)
{
    (void)func;
}
