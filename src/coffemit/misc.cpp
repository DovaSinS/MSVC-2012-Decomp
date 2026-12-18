// Other coffemit.obj routines. The compiled symbols are named after each
// function's address so the check can find them while they are open.
#define FindByOffset sub_101b68a0
#define CoffSpillIfileToTmpFile sub_101b6700
#define IfilePatchNbytes sub_101b6930
#define CoffSpillIfilesToTmpFiles sub_101b67b0

// @ 0x101b68a0 open other: two linked-list walks with a shared offset; not byte-exact yet
void* __fastcall FindByOffset(void* sym, unsigned off, unsigned* a, unsigned* b)
{
    (void)sym; (void)off; *a = 0; *b = 0;
    return 0;
}

// @ 0x101b6700 open other: fwrite and a global pool account; not byte-exact yet
void __fastcall CoffSpillIfileToTmpFile(void* f)
{
    (void)f;
}

// @ 0x101b6930 open other: walks the data buffer and patches each segment; not byte-exact yet
void __fastcall IfilePatchNbytes(char* data, unsigned a, unsigned b)
{
    (void)data; (void)a; (void)b;
}

// @ 0x101b67b0 open other: closes or reopens the temporary file for every Ifile; not byte-exact yet
void __fastcall CoffSpillIfilesToTmpFiles()
{
}
