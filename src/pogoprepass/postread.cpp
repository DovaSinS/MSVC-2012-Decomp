// After reading a flow graph: announce it, massage switch info, and combine zero-trip counts.
extern __declspec(thread) int tls_10744;
extern __declspec(thread) int tls_108b4;

struct tagFLOWGRAPH;

int __fastcall PogoPrepMassageSwitchInfo(tagFLOWGRAPH *fg);
int __fastcall PogoPrepCombineZeroTripCounts(tagFLOWGRAPH *fg);

// @ 0x10219600 open regalloc: the original uses one base register for both TLS variables and its Combine result via `neg eax / sbb eax,eax / neg eax`; the build spills fg into edi and duplicates the combine block
int __fastcall PogoPrepPostRead(tagFLOWGRAPH *fg)
{
    tls_10744 = 1;
    if (tls_108b4 != 0 || !PogoPrepMassageSwitchInfo(fg)) {
        int result = PogoPrepCombineZeroTripCounts(fg);
        return result ? -1 : 0;
    }
    return 0;
}
