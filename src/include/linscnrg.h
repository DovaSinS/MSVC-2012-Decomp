// Linear-scan register allocator: priority queue of live intervals.
#pragma once

struct tagLSRAINTERVAL {
    int field_0;                                // +0
    char pad_4[0x10];                           // +4
    void *field_14;                             // +0x14
    int field_18;                               // +0x18
};

typedef int (__fastcall *LSRACOMPARE)(tagLSRAINTERVAL **arr, int a, int b);

struct tagLSRAPRIQ {
    tagLSRAINTERVAL **arr;                      // +0
    int count;                                  // +4
    int capacity;                               // +8
    LSRACOMPARE compare;                        // +0xc
};

char *__fastcall getmem(unsigned int pool, unsigned int size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

void __fastcall LsraPriQAdd(tagLSRAPRIQ *q, tagLSRAINTERVAL *interval);
void __fastcall LsraPriQUpHeap(tagLSRAPRIQ *q, int index);
tagLSRAINTERVAL *__fastcall LsraPriQGetSpillCand(tagLSRAPRIQ *q);
void __fastcall LsraSpillInterval(tagLSRAINTERVAL *a, tagLSRAINTERVAL *b, tagLSRAPRIQ *q);
void __fastcall LsraPriQResize(tagLSRAPRIQ *q);
void __fastcall LsraSpillAtInterval(tagLSRAPRIQ *q, tagLSRAINTERVAL *a, tagLSRAPRIQ *q2);
