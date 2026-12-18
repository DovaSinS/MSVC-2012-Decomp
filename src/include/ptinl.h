// Bottom-up inlining information (ptinl.obj).
#pragma once

class BottomUpInformation {
    char field_0[0x39];
    unsigned char flags_39;

    bool CanWriteRealValue();

public:
    void set_ipPtlInlineeNoReturn(bool on);
};

struct tagBLOCKLIST {
    int key;                                        // +0
    tagBLOCKLIST *next;                             // +4
    int field_8;                                    // +8
};

int __fastcall PtInlFindInRealEntryList(tagBLOCKLIST *entry, tagBLOCKLIST **list);
