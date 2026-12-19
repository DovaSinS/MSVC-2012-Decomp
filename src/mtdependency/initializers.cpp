// One-word global initialisers from mtdependency.obj: each clears the
// wrapped global it names. The function carries its address.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
class MTDependencyGraph;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;

// @ 0x102848e0 exact
void sub_102848e0()
{
    g_MTDependencyGraph.value = 0;
}
