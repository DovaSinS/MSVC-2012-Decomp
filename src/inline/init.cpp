// One-time setup of the inliner's limits and tables.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value_;
public:
    operator T() const { return value_; }
    AccessControlled &operator=(T v) { value_ = v; return *this; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> InliningVolume;
extern AccessControlled<int, ValidateNoWorkerWrite> MaxInlineeSize;
void __fastcall InlInitNative();
void __fastcall InlInitNativeByte();
void __fastcall InlInitWvm();

// @ 0x100fbee0 exact
void __fastcall InlInit()
{
    int volume = InliningVolume;
    if (volume <= 6) {
        MaxInlineeSize = 0x10 << volume;
        InlInitNative();
        InlInitNativeByte();
        InlInitWvm();
        return;
    }
    MaxInlineeSize = 1000;
    InlInitNative();
    InlInitNativeByte();
    InlInitWvm();
}
