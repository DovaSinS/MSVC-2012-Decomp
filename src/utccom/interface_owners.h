#pragma once

struct _GUID;

// Each embedded COM interface starts with its own vtable pointer.
struct CC2 {
    char field_0[0xc];
    long references;
    void *file, *handler, *publics;
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CCOFF {
    long references;
    void *contributions, *symbolsRO, *symbolsRW, *tableRO, *tableRW;
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CCOFFSym {
    char field_0[0xc];
    long references;
    void *aux;
    struct XCOFFSymRO { virtual unsigned long __stdcall Release(); } symbolRO;
    struct XCOFFSymRW { virtual unsigned long __stdcall Release(); } symbolRW;
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CCOFFAuxSym {
    void *record;
    long references;
    struct XCOFFAuxSym { virtual unsigned long __stdcall Release(); } aux;
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CObjectContrib {
    void *section;
    long references;
    struct XObjectContrib { virtual unsigned long __stdcall Release(); } contribution;
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CLinkData {
    void *data;
    int size, ownsData, field_c;
    long references;
    struct XLinkDataRO { virtual unsigned long __stdcall Release(); } dataRO;
    void *dataRW;
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CLinkError {
    char field_0[0x24];
    long references;
    void *error;
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CPublicSym {
    int field_0;
    long references;
    void *symbol;
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CEnumExternalFilenames {
    char field_0[0x10];
    long references;
    void *names;
    int ExternalQueryInterface(const _GUID *, void **);
};
