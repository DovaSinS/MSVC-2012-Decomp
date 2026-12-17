// CLinkError and related accessors (utccom.obj).
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *);

struct CLinkError {
    static void operator delete(void *);
    char pad[0x24];
    long refcount;
    unsigned long ExternalRelease();
    struct XLinkError2 {
        virtual long __stdcall DwInfo(unsigned long *);
        virtual long __stdcall Objtk1(unsigned long long *);
        virtual long __stdcall Objtk2(unsigned long long *);
    };
};

// @ 0x102244a0 exact
unsigned long CLinkError::ExternalRelease()
{
    if (refcount) {
        InterlockedDecrement((volatile long *)&refcount);
        long n = refcount;
        if (!n) {
            delete this;
            return 0;
        }
        return n;
    }
    return 0;
// A fixed pool of recently-freed CLinkError objects: reuse them instead of freeing.
#include <cstdlib>
#include <cstring>

extern volatile int g_103e5f00;
extern void *g_103e5f04[];

struct CLinkError {
    static void operator delete(void *p);
};

// @ 0x10224190 exact
void CLinkError::operator delete(void *p)
{
    if (g_103e5f00 < 5) {
        memset(p, 0, 0x30);
        g_103e5f04[g_103e5f00] = p;
        g_103e5f00++;
    } else {
        free(p);
    }
}
