#pragma once

struct tagRICHTYPE;
struct tagSYMBOL;
struct tagSYMTAB;
struct tagMOD;
struct tagILMAP;
namespace TypeSystem {
struct Vftable;
class TRP;
struct ReaderMap;
struct ReaderVector;
struct SymbolMap;
class TRReader {
public:
    const char *start;
    const char *end;
    const char *cursor;
    int IsAtEndOfFile();
    void SkipString();
    unsigned short *ReadString();
    void SkipPadding();
    unsigned __int64 ReadUnsigned();
};

class Builder {
public:
    Builder();
    int field_0; // Type optimization enabled (!NoTypeOpt).
    int field_4;
    union { int field_8; ReaderMap *readers; };
    union { int field_c; ReaderVector *records; };
    union { int field_10; tagSYMTAB *symbols; };
    int field_14;
    union { int field_18; SymbolMap *ssrMap; };
    int ShouldBuildTypes(tagMOD *);
    void BuildTypesForModule(tagMOD *);
    void WalkRecordsInDebugIL(tagILMAP *, tagMOD *);
    void StoreVirtualFuncSymbol(tagSYMBOL *, tagMOD *);
    void MemoizeSymbolInHashTables(tagSYMBOL *);
    void AddSSRMapForVirtualFunctionSymbol(tagSYMBOL *, tagSYMBOL *, tagMOD *);
    tagSYMBOL *LookUpSymbolInSSRMap(unsigned long, tagMOD *);
    void TypeSymbolsInPrivateTable();
    void TypeAllGlobalSymbols();
    void ConnectVftablesWithTypes();
    void CreateVftable(tagRICHTYPE *, Vftable *, unsigned, TRP *);
    tagSYMBOL *LookUpSymbol(unsigned long);
    void AddEllipsisParameter(tagSYMBOL *, tagRICHTYPE *);
    void DestroyIntermediateDataStructures();
    void DestroyTypes();
    const char *GetString(const char *&cursor);
    void LinkVftableAndOwner(Vftable *, tagRICHTYPE *);
};
}
