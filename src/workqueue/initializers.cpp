// One-word global initialiser from workqueue.obj. The global has a public
// name; the function carries its address.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
class WorkQueue;
extern AccessControlled<WorkQueue *, ValidateNoWorkerWrite> g_WorkQueue;

// @ 0x10295220 exact
void sub_10295220()
{
    g_WorkQueue.value = 0;
}
