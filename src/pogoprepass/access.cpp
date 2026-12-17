// A base that guards writes to a value with a policy class.
class ValidateNoWorkerWrite {};

template <class T, class V>
struct AccessControlledBase {
    T value;
    // @ 0x10217490 exact
    const T operator+=(T rhs) {
        T sum = value + rhs;
        value = sum;
        return sum;
    }
};

template struct AccessControlledBase<__int64, ValidateNoWorkerWrite>;
