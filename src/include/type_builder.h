#pragma once

struct tagRICHTYPE;
struct tagSYMBOL;
struct tagSYMTAB;
namespace TypeSystem {
struct Vftable;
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
    int field_4, field_8, field_c;
    union { int field_10; tagSYMTAB *symbols; };
    int field_14, field_18;
    tagSYMBOL *LookUpSymbol(unsigned long);
    void AddEllipsisParameter(tagSYMBOL *, tagRICHTYPE *);
    void DestroyIntermediateDataStructures();
    void DestroyTypes();
    const char *GetString(const char *&cursor);
    void LinkVftableAndOwner(Vftable *, tagRICHTYPE *);
};
}
