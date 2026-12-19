#pragma once

// CodeView records start at the leaf discriminator, after the record length.
#pragma pack(push, 1)
struct lfEnum {
    unsigned short leaf, count, properties;
    unsigned long underlyingType, fieldList;
};
struct lfArray {
    unsigned short leaf;
    unsigned long elementType, indexType;
};
struct lfVBClass {
    unsigned short leaf, attributes;
    unsigned long baseType, vbptrType;
};
struct lfProc {
    unsigned short leaf;
    unsigned long returnType;
    unsigned char callingConvention, attributes;
    unsigned short parameterCount;
    unsigned long argumentList;
};
#pragma pack(pop)
