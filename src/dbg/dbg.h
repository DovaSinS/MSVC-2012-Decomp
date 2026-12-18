// Shared declarations for the debug-info emitter (dbg.obj).
#pragma once

struct tagSYMBOL;
struct tagLOCBLK;
struct tagMOD;
namespace CodeViewInfo { class BinaryAnnotation; }

namespace DebugInfoClasses {

// A buffer that words and dwords are appended to. Methods named by their addresses in c2.dll.
struct SymbolBuffer {
    void sub_1011a540(unsigned short);   // AppendWord
    void sub_10119cf0(unsigned);         // AppendDWord
    void sub_100fe4b0(const void *, unsigned, void **);  // GrowableBuffer::Append
    void sub_100feee0(const unsigned char &);           // Array::Append(const E&)
    void sub_100fe480(const unsigned char *, unsigned); // Array::Append(const E*, unsigned)
};

// Generates a relocation from one symbol to another.
struct DebugSSubsection {
    void *field_0;
    void sub_10119b10(int, tagSYMBOL *, tagSYMBOL *);  // GenerateReloc
};

class DebugSSymbols {
public:
    DebugSSubsection subsection;      // offset 4 (after the vptr)
    SymbolBuffer buffer;              // offset 8

    virtual void db_inlineSiteEnd();
    virtual void db_inlineSite(tagLOCBLK *, CodeViewInfo::BinaryAnnotation *);
    void db_buildinfo(unsigned long);
protected:
    virtual void db_funcend();
private:
    void db_cconst(tagSYMBOL *);
    void db_regsym(tagSYMBOL *);
    void db_sepstart(tagSYMBOL *, tagSYMBOL *, long, long);
    void db_annotation(tagSYMBOL *);
    void db_attrSlotSym(tagSYMBOL *);
    void MergeComequIntoSymbol(tagSYMBOL *, tagSYMBOL *, tagSYMBOL *);
    void wmdb_procstart(tagSYMBOL *);
};

}

// Callees by address.
char *__fastcall sub_101193c0(tagSYMBOL *, int, int);   // und_name_aux

struct IdScopeManager {
    void SetFuncSourceFileLine(tagSYMBOL *, unsigned long, unsigned long);

    bool IsIdCrossScope(tagMOD *, unsigned long);
    tagMOD *module;
    unsigned char pad[0x30];
    struct Map {
        struct Result { unsigned char field[8]; };
        Result sub_101be5b0(const void *pair);   // std::_Tree::insert
    } map;

    unsigned sub_1018b910(tagMOD *, bool, unsigned);  // EncodeIdCrossScope
    bool GetFuncSourceFileLine(tagSYMBOL *, unsigned long *, unsigned long *);
    void RecordExtraFile(tagSYMBOL *, unsigned long);
};

struct BottomUpInformation {
    bool sub_101094d0();                              // get_ipIsNoReturn
};

extern __declspec(thread) void *tls_dccc;
extern unsigned short g_10022368[];
