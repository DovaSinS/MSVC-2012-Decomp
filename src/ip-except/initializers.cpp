// One-word global initialisers from ip-except.obj: each clears the wrapped
// global it names. The function carries its address.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
namespace InterProceduralExceptionOptimization {
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> TreatExternalCallsOptimistically;
}

// @ 0x10283d40 exact
void sub_10283d40()
{
    InterProceduralExceptionOptimization::TreatExternalCallsOptimistically.value = 0;
}
