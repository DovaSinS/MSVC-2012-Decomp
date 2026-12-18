// Marking the blocks reached by a register's uses.
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"

struct tagSYM;
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    int field_4;
    unsigned start;
    unsigned end;
};
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

// A node on the list of instructions of a block.
struct MarkInstr {
    MarkInstr *next;                                // 0x0
    char pad[8];                                    // 0x4
    tagBLOCK *block;                                // 0xc, cluster at 0xb8
};

struct MarkBlockInfo {
    char pad[0xc];
    MarkInstr *instrs;                              // 0xc
};

struct MarkHotBlock {
    unsigned first;                                 // 0x0
    unsigned second;                                // 0x4
    char pad[8];                                    // 0x8
    unsigned flag;                                  // 0x10
    char pad2[4];                                   // 0x14
};

extern __declspec(thread) MarkBlockInfo **tls_f64c;
extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;
extern __declspec(thread) unsigned *tls_f678;
extern __declspec(thread) MarkHotBlock *tls_f680;

// @ 0x100c9060 open regalloc: the original keeps the result in ebx and the TLS base in edx; the build uses edx and edi, and reserves three stack words instead of five
unsigned __fastcall NColMarkSuccessors(unsigned a, tagSYM *b, unsigned c, unsigned d, unsigned e)
{
    unsigned result = a + 1;
    for (MarkInstr *instr = tls_f64c[a]->instrs; instr; instr = instr->next) {
        unsigned block = instr->block->cluster;
        unsigned start = tls_f648[block].field_24;
        if (start > e || start < d || !tls_f678[start] ||
            tls_f680[block].first != c ||
            !NColFindFirstOverlappingAvailRegion(b, start, start))
            continue;
        if (block < result)
            result = block;
        tls_f680[block].flag = 1;
    }
    return result;
}
