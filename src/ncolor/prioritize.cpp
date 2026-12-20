// build: ltcg
// The order in which the register candidates (lifetimes) are given their registers.
#include "ncolor_internal.h"

// A use or definition of a candidate, sorted by position.
struct NColAppearance {
    NColAppearance *next;                           // 0x0
    unsigned position;                              // 0x4
};

// A stretch of tuples in which a candidate is live.
struct NColLiveRange {
    NColLiveRange *next;                            // 0x0
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

// A candidate; 0x5c bytes, in an array whose entry 0 is not used.
struct tagNCOLLIFETIME {
    tagNCOLLIFETIME *next;                          // 0x0
    tagSYM *symbol;                                 // 0x4
    int field_8[2];
    NColLiveRange *ranges;                          // 0x10
    NColAppearance *definitions;                    // 0x14
    int field_18;
    NColAppearance *appearances;                    // 0x1c
    int field_20[6];
    void *preferredRanges;                          // 0x38
    void *lastPreferredRange;                       // 0x3c
    unsigned first;                                 // 0x40
    unsigned last;                                  // 0x44
    int priority;                                   // 0x48
    int field_4c[2];
    unsigned preferencePosition;                    // 0x54
    int field_58;
};

struct tagSYM {
    unsigned type;                                  // 0x0
};

// A block's entry in the table at tls_0.blocks.
struct BlockEntry {
    int field_0[11];
    unsigned loopDepth;                             // 0x2c
    int field_30;
};

struct tagNCOLDDSSYM {
    char field_0[12];
    tagNCOLDDSSYM *next;                            // 0xc
};

// The thread's block, as far as this function reads it.
struct ThreadState {
    char field_0[0xdcf4];
    int optimizing;                                 // 0xdcf4: the function is optimised
    char field_dcf8[0xdd08 - 0xdcf8];
    int forSpeed;                                   // 0xdd08: ... for speed
    char field_dd0c[0xf640 - 0xdd0c];
    tagNCOLLIFETIME *candidates;                    // 0xf640
    int field_f644;
    BlockEntry *blocks;                             // 0xf648
    int field_f64c;
    unsigned *blockOf;                              // 0xf650: the block each tuple is in
    Tuple **tuples;                                 // 0xf654: the tuple at each position
    char field_f658[0xf698 - 0xf658];
    unsigned longestBlock;                          // 0xf698: how many tuples the longest block has
    unsigned *blockLength;                          // 0xf69c: how many tuples each block has
    char field_f6a0[0xf6bc - 0xf6a0];
    tagNCOLDDSSYM listEnd;                          // 0xf6bc: what the last item of the list below points to
    tagNCOLDDSSYM *list;                            // 0xf6cc
    char field_f6d0[0xf6e0 - 0xf6d0];
    unsigned otherCount;                            // 0xf6e0: how many candidates are not integers or pointers
};
__declspec(thread) ThreadState tls_0;
extern int g_103f99a4;                             // FWvmSafe, an AccessControlled<int>

char *getmem(unsigned pool, unsigned size);
extern "C" __declspec(dllimport) void __cdecl qsort(void *base, unsigned count, unsigned size,
                                                    int (__cdecl *compare)(const void *, const void *));
int __cdecl NColColPriorityCompare(const void *a, const void *b);

int NColUsesOnlyConsts(Tuple *t);
void NColAddRegPrefRange(tagNCOLLIFETIME *life, unsigned start, unsigned end);
void NColMdAdjustPriority(tagNCOLLIFETIME **lists, unsigned maxDepth);

// From sortlists.cpp. It is here because it does not read its second argument: the link then leaves it out of the call.
__declspec(noinline) tagNCOLLIFETIME **NColSortAndOrderLists(tagNCOLLIFETIME **const lists, unsigned, unsigned count)
{
    tagNCOLLIFETIME **sorted = (tagNCOLLIFETIME **)getmem(8, count * 4 + 4);
    tagNCOLLIFETIME **out = sorted;
    tagNCOLLIFETIME **start = sorted;
    for (unsigned i = 0; i < 6; ++i) {
        tagNCOLLIFETIME *p = lists[i];
        while (p) {
            *out++ = p;
            p = p->next;
        }
        qsort(start, (unsigned)(out - start), 4, NColColPriorityCompare);
        start = out;
    }
    *out = 0;
    return sorted;
}

// Puts every candidate with an appearance on one of six lists and returns them as one array, list after list:
//   0  other than integer or pointer, live in one block     1  the same, live in several
//   2  integer or pointer, one block                        3  the same, several
//   4  its only definition uses nothing but constants (it can be computed again), one block      5  the same, several
// Within a list the greater priority comes first.
// @ 0x10184d70 forced 0,67,71,72,1,2,3,4,5,6,21,22,56,57,58,59,61,63,65,66,7,11,12,8,17,19,20,23,24,25,26,27,29,30,36,37,38,39,40,55,31,34,32,35,33,64,9,13,14,16,10,60,62,18,15,28,68,69,70/41,42,43,44,45,46,47,48,49,50,51,52,53,54; cse L53#5 off; reg range#2 eax; frame align pad; corder _range$1$3112 < tv1057 < _block$1$3114 < _count$1$3098 < tv1070 < _blockOf$1$3109; order 14 2 < 5
tagNCOLLIFETIME **NColPrioritizeCandidates(unsigned count, unsigned tupleCount)
{
    unsigned otherCount = 0;
    unsigned maxDepth = 0;

    if (!count || !tls_0.optimizing || g_103f99a4) {
        // Not optimising: the candidates in the opposite of the order they were made in.
        tagNCOLLIFETIME **sorted = (tagNCOLLIFETIME **)getmem(8, count * 4 + 4);
        for (unsigned i = 1; i <= count; ++i)
            sorted[count - i] = &tls_0.candidates[i];
        sorted[count] = 0;
        return sorted;
    }

    unsigned longest = tls_0.longestBlock + 4;
    int forSpeed = tls_0.forSpeed;
    unsigned kept = 0;
    tagNCOLLIFETIME *lists[6];
    for (int list = 0; list < 6; ++list)
        lists[list] = 0;

    for (unsigned i = 1; i <= count; ++i) {
        tagNCOLLIFETIME *life = &tls_0.candidates[i];
        NColAppearance *use = life->appearances;
        if (!use)
            continue;

        if (life->preferredRanges) {
            // The stretch next to the tuple that wants a certain register, at most 15 tuples of it.
            unsigned position = life->preferencePosition;
            for (NColLiveRange *range = life->ranges; range; range = range->next) {
                if (range->start == position) {
                    unsigned end = range->end;
                    if (end >= position + 15)
                        end = position + 15;
                    NColAddRegPrefRange(life, position, end);
                    break;
                }
                if (range->end == position) {
                    unsigned start = range->start;
                    if (position > 15 && start <= position - 15)
                        start = position - 15;
                    NColAddRegPrefRange(life, start, position);
                    break;
                }
            }
        }

        unsigned *blockOf = tls_0.blockOf;
        int priority;
        int local;
        if (blockOf[life->first] == blockOf[life->last]) {
            // The shorter, the earlier.
            priority = life->first - life->last + tupleCount;
            local = 1;
        } else {
            // Per block: what its appearances are worth, or what the register costs where it only passes through.
            local = 0;
            NColLiveRange *range = life->ranges;
            priority = 0;
            if (forSpeed) {
                for (; range; range = range->next) {
                    unsigned lastBlock = blockOf[range->end];
                    for (unsigned block = blockOf[range->start];; ++block) {
                        if (tls_0.blocks[block].loopDepth > maxDepth)
                            maxDepth = tls_0.blocks[block].loopDepth;
                        if (use && blockOf[use->position] == block) {
                            unsigned uses = 1;
                            use = use->next;
                            while (use && blockOf[use->position] == block) {
                                ++uses;
                                use = use->next;
                            }
                            priority += (longest - tls_0.blockLength[block]) * uses * 8 << 2 * tls_0.blocks[block].loopDepth;
                        } else {
                            priority -= tls_0.blockLength[block] << 2 * tls_0.blocks[block].loopDepth;
                        }
                        if (block == lastBlock)
                            break;
                    }
                }
            } else {
                for (; range; range = range->next) {
                    unsigned lastBlock = blockOf[range->end];
                    for (unsigned block = blockOf[range->start];; ++block) {
                        if (use && blockOf[use->position] == block) {
                            unsigned uses = 1;
                            use = use->next;
                            while (use && blockOf[use->position] == block) {
                                ++uses;
                                use = use->next;
                            }
                            priority += (longest - tls_0.blockLength[block]) * uses * 8;
                        } else {
                            priority -= tls_0.blockLength[block];
                        }
                        if (block == lastBlock)
                            break;
                    }
                }
            }
        }
        life->priority = priority;

        int list;
        if ((1 << ((life->symbol->type >> 12) & 0x1f)) & 0x1e) {
            NColAppearance *definition = life->definitions;
            if (definition && !definition->next && NColUsesOnlyConsts(tls_0.tuples[definition->position]))
                list = local ? 4 : 5;
            else
                list = local ? 2 : 3;
        } else {
            list = local ? 0 : 1;
            ++otherCount;
        }
        ++kept;
        life->next = lists[list];
        lists[list] = life;
    }

    tls_0.otherCount = otherCount;
    NColMdAdjustPriority(lists, maxDepth);
    return NColSortAndOrderLists(lists, maxDepth, kept);
}

// From queries.cpp. It is here because it takes addresses inside the thread's block: without such a function the link
// knows that no pointer leads there, and keeps `candidates` in a register over the stores into the sorted array.
void NColDdsDeleteListItem(tagNCOLDDSSYM *item)
{
    tagNCOLDDSSYM **link = &tls_0.list;
    tagNCOLDDSSYM *current;
    while ((current = *link) != &tls_0.listEnd && current != item)
        link = &current->next;
    if (current != &tls_0.listEnd)
        *link = current->next;
}
