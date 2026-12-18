// Symbol-table types used by the debug-info emitter.
#pragma once

enum tagSSR_TYPE;
struct tagMOD;

// The extended record reached through a symbol's field_5f.
struct tagSymDetail {
    unsigned char field_0[0x20];
    unsigned field_20;
};

// A lexical block passed to db_inlineSite.
struct tagLOCBLK {
    unsigned char field_0[0x10];
    void *field_10;
};

// The per-block record reached through a tagLOCBLK's field_10.
struct LocDetail {
    unsigned char field_0[4];
    void *field_4;
    tagMOD *field_8;
    unsigned char field_c[0x2c - 0xc];
    unsigned field_2c;
};

// The binary annotation passed to db_inlineSite.
namespace CodeViewInfo {
class BinaryAnnotation {
public:
    unsigned char field_0[0x20];
    const unsigned char *field_20;
    const unsigned char *field_24;
};
}

// A node in the annotation list reached through a symbol's field_10.
struct BioAnnNode {
    BioAnnNode *next;
    char *name;
};

// The compiler's symbol, as far as the debug emitter is concerned.
#pragma pack(push, 1)
struct tagSYMBOL {
    void *field_0;
    unsigned field_4;
    unsigned char field_8[8];             // up to 0x10
    BioAnnNode *field_10;
    unsigned char field_14[4];            // up to 0x18
    unsigned field_18;
    unsigned char field_1c[4];            // up to 0x20
    unsigned field_20;
    unsigned char field_24[8];            // up to 0x2c
    unsigned field_2c;
    unsigned char field_30[4];        // up to 0x34
    unsigned char field_34;
    unsigned char field_35;
    unsigned char field_36[5];        // up to 0x3b
    unsigned field_3b;                // 0x3b, spans 0x3b..0x3e
    unsigned char field_3f;
    unsigned char field_40;           // 0x40
    unsigned char field_41;           // 0x41
    unsigned char field_42[0x59 - 0x42];
    unsigned field_59;
    unsigned char field_5d[0x5f - 0x5d];
    tagSymDetail *field_5f;
    unsigned char field_63[0x70 - 0x63];
    unsigned field_70;
    unsigned field_74;
};
#pragma pack(pop)

tagSSR_TYPE __fastcall sub_10116a20(tagSYMBOL *);
unsigned __fastcall sub_101239c0(tagSSR_TYPE);
