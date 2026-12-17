// Which register-colouring pass to run; the new one keeps a per-thread snapshot.
class ValidateNoWorkerWrite { };

template <class T, class V> class AccessControlled {
    T value;
public:
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;

struct tagFUNC;

extern __declspec(thread) unsigned char tls_state[0xdd04];
#define DA24   (*(int *)(tls_state + 0xda24))
#define DCF4   (*(void **)(tls_state + 0xdcf4))
#define DD00   (*(int *)(tls_state + 0xdd00))

void __fastcall RegSimpleAssignBody(tagFUNC *);
void __fastcall NColor(tagFUNC *);

// @ 0x10225010 open regalloc: the original keeps the TLS index in ebx and reloads the TLS base after the call
void __fastcall EhgColor(tagFUNC *func)
{
    if (!UseNewColor) {
        RegSimpleAssignBody(func);
        return;
    }
    void *saved = DCF4;
    DD00 = 1;
    DCF4 = 0;
    NColor(func);
    DD00 = (saved == 0);
    DCF4 = saved;
    DA24 = 1;
}
