// Functions of pogoprepass.obj not yet matched. Each is left open with a note on what is still unknown.

struct tagCALLGRAPHNODE;
struct tagPOGODATASET;
struct tagFLOWGRAPH;
struct tagSYMBOL;
struct tagPROBEINFO;
union tagPGDVALUECOUNTRECORD;
struct tagPGDVALUEDATARECORD;
struct tagPGDFUNCRECORD;

// @ 0x10218290 open other: not yet examined
void __fastcall PogoPrepClearPGDDataSet(tagCALLGRAPHNODE *a, tagPOGODATASET *b) {}

// @ 0x102190e0 open other: not yet examined
void __fastcall PogoPrepMergePGDDataSet(tagCALLGRAPHNODE *a, tagPOGODATASET *b, tagPOGODATASET *c) {}

// @ 0x1021ac90 open other: not yet examined
void __fastcall PogoPrepWritePartialInlinee(tagCALLGRAPHNODE *a, tagPOGODATASET *b) {}

// @ 0x102179b0 open other: not yet examined
tagPOGODATASET *__fastcall PogoPrepAllocateDataSet(tagCALLGRAPHNODE *a, unsigned long b) { return 0; }

// @ 0x10218ea0 open other: not yet examined
int __fastcall PogoPrepGetCombinedValueInfoSize(tagPROBEINFO *a, tagPROBEINFO *b) { return 0; }

// @ 0x1021a320 open other: not yet examined
void __fastcall PogoPrepUpdateDynInst(tagCALLGRAPHNODE *a, tagCALLGRAPHNODE *b, tagPOGODATASET *c) {}

// @ 0x10218870 open other: not yet examined
tagPROBEINFO *__fastcall PogoPrepCopyValueInfo(tagPROBEINFO *a) { return 0; }

// @ 0x10218920 open other: not yet examined
void __fastcall PogoPrepDecideLtcgLevelCodegen() {}

// @ 0x102187d0 open other: not yet examined
tagPOGODATASET *__fastcall PogoPrepCopyDataSet(tagCALLGRAPHNODE *a, tagPOGODATASET *b, unsigned c) { return 0; }

// @ 0x1021a000 open other: not yet examined
int __fastcall PogoPrepReadValueCounts(tagFLOWGRAPH *a) { return 0; }

// @ 0x10219530 open other: not yet examined
void __fastcall PogoPrepOutputValueData(tagPGDVALUECOUNTRECORD *a, tagPGDVALUEDATARECORD *b, tagPGDFUNCRECORD *c, unsigned long d) {}

// @ 0x10219440 open other: not yet examined
void __fastcall PogoPrepOptimization() {}

// @ 0x10219190 open other: not yet examined
void __fastcall PogoPrepMergeValueInfo(tagPROBEINFO *a, tagPROBEINFO *b) {}

// @ 0x10218fe0 open other: not yet examined
int __fastcall PogoPrepMassageSwitchInfo(tagFLOWGRAPH *a) { return 0; }

// @ 0x10218bc0 open other: not yet examined
void __fastcall PogoPrepDynamicInfo() {}

// @ 0x10217d80 open other: not yet examined
void __fastcall PogoPrepAnnotateDataSet(tagSYMBOL *a, tagPOGODATASET *b, tagFLOWGRAPH *c) {}

// @ 0x10218300 open other: not yet examined
void __fastcall PogoPrepCombineDataSetsOnPath(tagCALLGRAPHNODE *a, unsigned b, unsigned c) {}

// @ 0x10217580 open other: not yet examined
void __fastcall PogoPrepAddDataSet(tagCALLGRAPHNODE *a, tagPOGODATASET *b, tagPOGODATASET *c) {}
