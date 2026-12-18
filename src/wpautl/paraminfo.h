#pragma once

struct tagSYMBOL;
struct tagFUNC;
struct tagCONSTPARAMINFO;
struct tagWPAPARAMINFO {
    tagSYMBOL *symbol;
    tagWPAPARAMINFO *next;
    tagCONSTPARAMINFO *constant;
    unsigned char field_c[4];
    unsigned char alignment;
    unsigned char isRestrict : 1;
};

tagWPAPARAMINFO *WpaFindMemorizedParamInfo(tagFUNC *, tagSYMBOL *);
