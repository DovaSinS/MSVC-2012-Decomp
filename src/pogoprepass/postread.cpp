// After reading a flow graph: announce it, massage switch info, and combine zero-trip counts.
// The two flags live in one thread block; spelling them as fields of one struct
// keeps the store to field_10744 ahead of the load of field_108b4, as in the original.
struct PogoPrepTlsState {
    unsigned char pad_0[0x10744];
    int field_10744;
    unsigned char pad_10748[0x108b4 - 0x10748];
    int field_108b4;
};
extern __declspec(thread) PogoPrepTlsState tls_0;

struct tagFLOWGRAPH;

int __fastcall PogoPrepMassageSwitchInfo(tagFLOWGRAPH *fg);
int __fastcall PogoPrepCombineZeroTripCounts(tagFLOWGRAPH *fg);

// @ 0x10219600 exact
int __fastcall PogoPrepPostRead(tagFLOWGRAPH *fg)
{
    tls_0.field_10744 = 1;
    if (tls_0.field_108b4 != 0) {
        if (PogoPrepMassageSwitchInfo(fg) == 0)
            return 0;
    }
    return PogoPrepCombineZeroTripCounts(fg) != 0;
}
