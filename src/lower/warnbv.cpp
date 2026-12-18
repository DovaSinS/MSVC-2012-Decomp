// Lowering: clearing the warning bit vectors.
struct tagBV;

extern __declspec(thread) tagBV *tls_ed60;
extern __declspec(thread) tagBV *tls_ed64;
void __fastcall SbvFree(tagBV *bv);

// @ 0x101ae360 exact
void __fastcall LoClearWarnBVs()
{
    SbvFree(tls_ed60);
    SbvFree(tls_ed64);
}
