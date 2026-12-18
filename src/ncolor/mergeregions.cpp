// Joining tuple regions that cover consecutive points on the same block.
struct tagBLOCK {
    tagBLOCK *field_0;                          // 0
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                        // 0
    tagNCOLTUPRGN *field_4;                     // 4
    unsigned start;                             // 8
    unsigned end;                               // 0xc
};

extern __declspec(thread) unsigned *tls_f650;
extern __declspec(thread) tagBLOCK **tls_f64c;
int __fastcall NColBlIsSucc(tagBLOCK *, tagBLOCK *);

// @ 0x10186af0 forced 0,1,2,3,6,7,8,9,4,5
void __fastcall NColMergeAdjacentRanges(tagNCOLTUPRGN *list)
{
    tagNCOLTUPRGN *cur = list->next;
    if (!cur)
        return;
    do {
        unsigned end = list->end;
        if (end + 1 == cur->start) {
            tagBLOCK *block = tls_f64c[tls_f650[end]];
            tagBLOCK *succ = block->field_0;
            if (NColBlIsSucc(succ, block)) {
                list->end = cur->end;
                list->next = cur->next;
                if (list->next)
                    list->next->field_4 = list;
                continue;
            }
        }
        list = cur;
    } while ((cur = list->next) != 0);
}
