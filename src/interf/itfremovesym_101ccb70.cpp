#include "internal.h"

struct PasIndexEntry {
    PasIndexEntry *next;
    tagSYM *sym;
};

struct PasRecord {
    char field_0[0x34];
    PasRecord *next;
    PasIndexEntry *symbols;
};

extern __declspec(thread) int tls_ebc0;
extern __declspec(thread) PasIndexEntry **tls_ebf0;
extern __declspec(thread) tagBV **tls_ebf4;
extern __declspec(thread) tagBV *tls_ec14;
extern __declspec(thread) PasRecord *tls_ec30;
extern __declspec(thread) PasRecord *tls_ec34;
extern __declspec(thread) PasRecord *tls_ec44;
extern __declspec(thread) unsigned tls_ec48;

unsigned ItfGetSymNum(tagSYM *sym);
void FbvClrBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestAndClrBit(tagBV *bv, unsigned long bit);

static __forceinline void RemoveRecordSym(PasRecord *record, tagSYM *sym)
{
    PasIndexEntry *prev = 0;
    for (PasIndexEntry *entry = record->symbols; entry; entry = entry->next) {
        if (entry->sym == sym) {
            if (!prev)
                record->symbols = entry->next;
            else
                prev->next = entry->next;
            break;
        }
        prev = entry;
    }
}

// @ 0x101ccb70 exact
void __fastcall ItfRemoveSym(tagSYM *sym)
{
    if (!tls_ebc0)
        return;

    for (unsigned pas = 1; pas < tls_ec48; ++pas) {
        PasIndexEntry *prev = 0;
        for (PasIndexEntry *entry = tls_ebf0[pas]; entry; entry = entry->next) {
            if (entry->sym == sym) {
                FbvClrBit(tls_ebf4[pas], ItfGetSymNum(sym));
                if (!prev)
                    tls_ebf0[pas] = entry->next;
                else
                    prev->next = entry->next;
                break;
            }
            prev = entry;
        }
    }

    RemoveRecordSym(tls_ec30, sym);
    RemoveRecordSym(tls_ec34, sym);
    for (PasRecord *record = tls_ec44; record; record = record->next)
        RemoveRecordSym(record, sym);
    SbvTestAndClrBit(tls_ec14, sym->field_20);
}
