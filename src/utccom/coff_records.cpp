// build: /GS
#include <excpt.h>
#include <stddef.h>

struct _EXCEPTION_POINTERS;
struct tagSYMBOL;
struct tagCOFF_PHYSSECT;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
int CoffGetAuxSymCount(void *);
void LtcgGetSymComdat(tagSYMBOL *, int *, unsigned char *);
unsigned long WriteReloc(tagCOFF_PHYSSECT *, unsigned long, char *);
int CoffCopySectionContent(void *, char *, unsigned);

// Each COM interface is embedded in an owner that holds the backing record.
template<class Owner, class Interface>
inline Owner *owner(Interface *iface)
{
    return (Owner *)((char *)iface - offsetof(Owner, iface));
}

struct AuxRecord {
    unsigned long tagIndex;
    unsigned long totalSize;
    unsigned long checkSum;
    unsigned short number;
    unsigned char selection;
};
struct AuxEntry {
    char field_0[12];
    AuxRecord *record;
};
struct CCOFFAuxSym {
    struct XCOFFAuxSym {
        virtual long __stdcall MiscTotalSize(unsigned long *);
        virtual long __stdcall TagIndex(unsigned long *);
        virtual long __stdcall CheckSum(unsigned long *);
        virtual long __stdcall SelType(unsigned char *);
    };
    AuxEntry *entry;
    unsigned field_4;
    XCOFFAuxSym iface;
};

struct SymbolRecord {
    char field_0[14];
    unsigned short type;
    char field_10[20];
    int section;
};
struct SymbolEntry {
    int kind;
    int section;
    int field_8;
    SymbolRecord *record;
};
struct CCOFFSym {
    struct XCOFFSymRW {
        virtual long __stdcall SetISection(int);
        virtual long __stdcall Type(unsigned short *);
        virtual long __stdcall CAuxSym(unsigned char *);
    };
    SymbolEntry *entry;
    char field_4[20];
    XCOFFSymRW iface;
};
struct CPublicSym {
    struct XPublicSym {
        virtual long __stdcall FComdat(int *, unsigned char *);
        virtual long __stdcall ISym(unsigned __int64 *);
    };
    union { tagSYMBOL *symbol; int index; };
    unsigned field_4;
    XPublicSym iface;
};
struct CObjectContrib {
    struct XObjectContrib {
        virtual long __stdcall RgRelocsEx(unsigned char *, unsigned long);
        virtual long __stdcall PbContents(unsigned char *, unsigned long, unsigned long *);
    };
    tagCOFF_PHYSSECT *section;
    unsigned field_4;
    XObjectContrib iface;
};

// The scope tables refer to compiler-generated filters and handlers outside
// the public function ranges. All eleven filters call ComExceptFilter and
// the handlers return E_ABORT; the checker cannot pair the local labels.
// @ 0x101ad320 open 89% other: SEH table filter at 0x102d2325 has no public counterpart
long __stdcall CCOFFAuxSym::XCOFFAuxSym::MiscTotalSize(unsigned long *out)
{
    __try {
        *out = owner<CCOFFAuxSym>(this)->entry->record->totalSize;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x101ad370 open 89% other: SEH table filter at 0x102d27b2 has no public counterpart
long __stdcall CCOFFAuxSym::XCOFFAuxSym::TagIndex(unsigned long *out)
{
    __try {
        *out = owner<CCOFFAuxSym>(this)->entry->record->tagIndex;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x101961c0 open 89% other: SEH table filter at 0x102d1e52 has no public counterpart
long __stdcall CCOFFAuxSym::XCOFFAuxSym::CheckSum(unsigned long *out)
{
    __try {
        *out = owner<CCOFFAuxSym>(this)->entry->record->checkSum;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10198060 open 89% other: SEH table filter at 0x102d2636 has no public counterpart
long __stdcall CCOFFAuxSym::XCOFFAuxSym::SelType(unsigned char *out)
{
    __try {
        *out = owner<CCOFFAuxSym>(this)->entry->record->selection;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10194d00 open 91% other: SEH table filter at 0x102d2657 is unnamed; case 2 stays ahead of the abort test
long __stdcall CCOFFSym::XCOFFSymRW::SetISection(int section)
{
    __try {
        SymbolEntry *entry = owner<CCOFFSym>(this)->entry;
        // A switch gives the two decrements used to dispatch the section case.
        switch (entry->kind) {
        case 2:
            entry->record->section = section;
            break;
        default:
            entry->section = section;
        }
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x1018a580 open 91% other: SEH table filter at 0x102d2857 has no public counterpart
long __stdcall CCOFFSym::XCOFFSymRW::Type(unsigned short *out)
{
    __try {
        SymbolEntry *entry = owner<CCOFFSym>(this)->entry;
        *out = entry->kind > 2 ? entry->record->type : 0;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x1018a4a0 open 88% other: SEH table filter at 0x102d1e31 has no public counterpart
long __stdcall CCOFFSym::XCOFFSymRW::CAuxSym(unsigned char *out)
{
    __try {
        *out = (unsigned char)CoffGetAuxSymCount(owner<CCOFFSym>(this)->entry);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10199780 open 88% other: SEH table filter at 0x102d2074 has no public counterpart
long __stdcall CPublicSym::XPublicSym::FComdat(int *comdat, unsigned char *selection)
{
    __try {
        LtcgGetSymComdat(owner<CPublicSym>(this)->symbol, comdat, selection);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x1019b2d0 open 89% other: SEH table filter at 0x102d22d9 has no public counterpart
long __stdcall CPublicSym::XPublicSym::ISym(unsigned __int64 *out)
{
    __try {
        *out = owner<CPublicSym>(this)->index;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x100f5e30 open 88% other: SEH table filter at 0x102d2615 has no public counterpart
long __stdcall CObjectContrib::XObjectContrib::RgRelocsEx(unsigned char *buffer, unsigned long)
{
    __try {
        WriteReloc(owner<CObjectContrib>(this)->section, 0, (char *)buffer);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x100f5940 open 85% other: unnamed SEH filter at 0x102d24e6; size passed where LTCG pushes ecx
long __stdcall CObjectContrib::XObjectContrib::PbContents(unsigned char *buffer, unsigned long size,
                                                        unsigned long *written)
{
    __try {
        *written = CoffCopySectionContent(owner<CObjectContrib>(this)->section, (char *)buffer, size);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}
