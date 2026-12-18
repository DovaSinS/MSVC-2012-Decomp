// Reading element types out of a signature.

struct tagCORSIG;
enum CorElementType {};
unsigned char *WvmCorsigSkipCMod(tagCORSIG *sig);

// @ 0x101b0ee0 exact
int WvmSigIsET(tagCORSIG *sig, CorElementType type)
{
    return *WvmCorsigSkipCMod(sig) == type;
}
