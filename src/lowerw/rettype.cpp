// Finding the nontrivial return type in a method signature.
struct tagCORSIG;
#pragma pack(1)
struct tagSYMBOL {
    char pad_0[0x3b];
    unsigned int flags;
};
#pragma pack()

extern "C" tagCORSIG * __fastcall ModGetCorSig(tagSYMBOL *, int);
extern "C" unsigned char * __fastcall WvmCorsigSkipCMod(tagCORSIG *);

// @ 0x101b0e90 open regalloc: the original homes ECX (push ecx/pop ecx) and uses a branch chain for the type byte; ours has no home and a branchless mask
tagCORSIG * __fastcall WvmGetNontrivialRetTypeFromSig(tagSYMBOL *sym)
{
    tagCORSIG *sig = ModGetCorSig(sym, 0);
    if ((sym->flags & 0x1f) == 6)
        return sig;
    if (!sig)
        return 0;
    unsigned char c = *WvmCorsigSkipCMod(sig);
    if (!c || c <= 0xd)
        return 0;
    if (c <= 0x19)
        return sig;
    return 0;
}
