// Generating a temporary COFF file name (coffemit.obj).
// The compiled symbol is named after this function's address so the check can find it while it is open.
#define CoffGetTmpFileName sub_101b6640

// @ 0x101b6640 open frame: the original has a /GS cookie and an alloca probe frame
unsigned short* __fastcall CoffGetTmpFileName()
{
    return 0;
}
