// Pogo (profile-guided optimisation) entry points. The bodies below are placeholders: the real functions walk the
// compiler's tuple graph, its basic blocks and its profile database. Reconstructing each one needs the internal
// structs of tagFUNC, tagBLOCK, tagPROBEINFO and the Pogo database interface, which are not in the public symbols.
#include "fleet/pogo_main.h"

// @ 0x102019c0 open other: needs the tuple flag/opcode predicates of a zero-trip test; not reconstructed
int PogoAllowZeroTripTest(Tuple *) { return 0; }

// @ 0x10201a60 open other: the original computes func+0x50 with the 6-byte add ecx,0x50; the build emits lea ecx,[ecx+0x50]
int PogoAlwaysInline(tagSYMBOL *) { return 0; }

// @ 0x10201b30 open other: walks blocks and calls PogoAnnotateBranch; structs not reconstructed
void PogoAnnotateBranches(tagFUNC *) {}

// @ 0x10201cf0 open other: needs the catch-return tuple shape; not reconstructed
void PogoAnnotateCatchRet(Tuple *) {}

// @ 0x10202320 open other: needs tagPROBEINFO and the 64-bit ratio computation; not reconstructed
void PogoAnnotateValueBranch(Tuple *, __int64, __int64) {}

// @ 0x102023a0 open other: needs tagPROBEINFO pool fields; not reconstructed
tagPROBEINFO *PogoAnnotateValueOpFromPool(Tuple *, __int64, unsigned, int) { return 0; }

// @ 0x102024e0 open other: walks a tagBLOCK's instructions to bind a call probe; not reconstructed
void PogoBindCallProbe(tagBLOCK *, Tuple *) {}

// @ 0x10202e80 open other: needs the call-tuple predicates; not reconstructed
int PogoCallNeedsProbes(Tuple *) { return 0; }

// @ 0x10202f20 open other: recursive loop walk with TLS state; not reconstructed
int PogoCanBindProbesInLoops(tagLOOP *, tagFUNC *) { return 0; }

// @ 0x10202fa0 open other: walks branch tuples and calls PogoBranchInverted; not reconstructed
void PogoCheckBranches(tagFUNC *) {}

// @ 0x10203970 open other: needs tagPROBEINFO branch fields; not reconstructed
void PogoDuplicateBranch(Tuple *, Tuple *, int) {}

// @ 0x102039f0 open other: needs tagPROBEINFO call-intrinsic fields; not reconstructed
void PogoDuplicateCallIntrin(Tuple *, Tuple *, int) {}

// @ 0x10203d20 open other: rewrites OPEXITGOTO tuples; not reconstructed
void PogoFixOPEXITGOTOs(tagFUNC *) {}

// @ 0x10204170 open other: builds the profile entry tuple; not reconstructed
void PogoGenEntry(tagFUNC *, Tuple *) {}

// @ 0x10204260 open other: builds a profile thunk; not reconstructed
void PogoGenerateThunk(tagFUNC *) {}

// @ 0x10204420 open other: needs tagPROBEINFO late-intrinsic fields; not reconstructed
void PogoHandleLateIntrinsicBranch(Tuple *, int) {}

// @ 0x102044b0 open other: needs tagARC struct and arc probe enums; not reconstructed
void PogoHandleTrivialCycle(tagARC *, POGOARCPROBE_ENUM *) {}

// @ 0x102045f0 open other: needs tagPROBEINFO call-info pool; not reconstructed
int PogoInsertCallProbe(Tuple *, Tuple *, POGOCALLPROBETYPES) { return 0; }

// @ 0x102053a0 open other: lowers probes over a whole function; not reconstructed
void PogoLowerProbes(tagFUNC *) {}

// @ 0x102054f0 open other: measures block counts and marks labels hot or cold; not reconstructed
void PogoMarkHotColdLabels(tagFUNC *) {}

// @ 0x10205650 open other: needs the Pogo database imports and tagMOD fields; not reconstructed
void PogoModuleInit(tagMOD *, unsigned short *) {}

// @ 0x10205750 open other: needs PogoDb* imports and the override struct; not reconstructed
void PogoOverridePragStat(tagSYMBOL *) {}

// @ 0x10205ab0 open other: places path probes over a function; not reconstructed
void PogoPlacePathProbes(tagFUNC *) {}

// @ 0x10205bd0 open other: needs probe scale tuple fields; not reconstructed
void PogoPlaceScaleProbes(Tuple *, Tuple *) {}

// @ 0x10205cc0 open other: pre-probes a zero-trip test in a tagBLOCK; not reconstructed
int PogoPreProbeZeroTripTest(tagBLOCK *) { return 0; }

// @ 0x10205f90 open other: probes all branches of a function; not reconstructed
void PogoProbeBranches(tagFUNC *) {}

// @ 0x102060b0 open other: inserts a call probe in a tagBLOCK; not reconstructed
void PogoProbeCall(tagBLOCK *, Tuple *) {}

// @ 0x10206190 open other: inserts the entry probe of a function; not reconstructed
void PogoProbeEntry(tagFUNC *) {}

// @ 0x10206280 open other: needs tagPROBEINFO and region helpers; not reconstructed
void PogoProbeExcept(tagFUNC *, tagBLOCK *, Tuple *) {}

// @ 0x10206760 open other: needs tagPROBEINFO of an intrinsic function; not reconstructed
Tuple *PogoProbeIntrinsicFuncPre(Tuple *, tagPROBEINFO **) { return 0; }

// @ 0x10206d30 open other: quicksorts arcs by count; not reconstructed
void PogoQuickSortArcs(tagARC ***, unsigned **, long, long) {}

// @ 0x10206e00 open other: the bucket sort and comparison order of the original are not reproduced
void PogoQuickSortArcsRec(long, long) {}

// @ 0x10206f70 open other: reads simple probes from the profile database; not reconstructed
int PogoReadSimpleProbes() { return 0; }

// @ 0x102071f0 open other: needs the tuple-remove predicates and TLS flags; not reconstructed
void PogoRemoveProbes(tagFUNC *) {}

// @ 0x102075c0 open other: needs tagCALLGRAPHNODE fields and symbol flags; not reconstructed
int PogoShouldSpeculativeInline(tagCALLGRAPHNODE *, __int64, tagSYMBOL *) { return 0; }

// @ 0x10207720 open other: rewrites a conditional tuple to an unconditional branch; not reconstructed
void PogoTupCondToUncondBranch(Tuple *, int) {}

// @ 0x102078f0 open other: needs the tuple predicates for a simple probe; not reconstructed
int PogoTupNeedsSimpleProbe(Tuple *) { return 0; }

// @ 0x10207a90 open other: removes a branch tuple and fixes its neighbours; not reconstructed
void PogoTupRemoveBranch(Tuple *) {}

// @ 0x10207bb0 open other: removes a call tuple and fixes its neighbours; not reconstructed
void PogoTupRemoveCall(Tuple *) {}

// @ 0x10207db0 open other: writes the function's profile information to the database; not reconstructed
void PogoWriteFunctionInfo(tagFUNC *, long, int) {}
