// Adding loads where a value moves between traces: for each nested block whose cluster lies outside the
// given window, the point recorded for that cluster is split out of its region and loaded.
struct BlockForTransfer;
struct BlockNest {
    BlockNest *next;                        // 0
    char pad[8];                            // 4
    BlockForTransfer *nested;               // 0xc
};
struct BlockForTransfer {
    char pad[0xc];
    BlockNest *nests;                       // 0xc
    char pad2[0xb8 - 0x10];
    unsigned cluster;                       // 0xb8
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                    // 0
    int field_4;
    unsigned start;                         // 8
    unsigned end;                           // 0xc
};

struct tagSYM;
struct tagNCOLREGION;
struct tagNCOLLIFETIME {
    char pad[4];
    tagSYM *sym;                            // 4
};

struct BlockData {
    char pad[0x24];
    unsigned field_24;                      // 0x24
    char pad2[0x34 - 0x28];                 // the array is strided 0x34
};

extern __declspec(thread) unsigned *tls_f650;
extern __declspec(thread) BlockForTransfer **tls_f64c;
extern __declspec(thread) BlockData *tls_f648;

tagNCOLTUPRGN *NColTupInRegion(tagNCOLREGION *, unsigned);
unsigned NColLoadPoint(unsigned, unsigned, tagSYM *);
void NColInsertTupRegion(tagNCOLREGION *, unsigned, unsigned);
void NColExtraLoad(tagNCOLLIFETIME *, tagNCOLREGION *, unsigned, unsigned, tagNCOLLIFETIME *);

// @ 0x100c70b0 open regalloc: the profiled build keeps the point in edx across NColTupInRegion (lea ecx,[edx+1]) and spills
// regalloc: life, the TLS base, the old range end and the loaded point into five fixed slots; the plain build reloads the
// regalloc: point from [ebp+8] with inc, reserves only four slots, and orders the prologue stores differently.
void __fastcall NColAddTransferLoads(tagNCOLLIFETIME *life, tagNCOLREGION *region,
                                      unsigned reg, tagNCOLLIFETIME *srcLife,
                                      unsigned first, unsigned last)
{
    BlockForTransfer *block = tls_f64c[tls_f650[reg]];
    for (BlockNest *nest = block->nests; nest; nest = nest->next) {
        unsigned cluster = nest->nested->cluster;
        if (cluster > last || cluster < first) {
            unsigned point = tls_f648[cluster].field_24;
            tagNCOLTUPRGN *tup = NColTupInRegion(region, point);
            if (tup) {
                unsigned oldEnd = tup->end;
                unsigned loaded = NColLoadPoint(point + 1, oldEnd, life->sym);
                if (point > tup->start) {
                    tup->end = point - 1;
                    NColInsertTupRegion(region, loaded, oldEnd);
                } else {
                    tup->start = loaded;
                    NColExtraLoad(life, region, loaded, cluster, srcLife);
                }
            }
        }
    }
}
