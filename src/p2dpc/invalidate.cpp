// @ 0x102347a0 exact

struct FlagsObj { char pad[0x50]; unsigned char flags; };
struct Elem { char pad[0xc]; FlagsObj *obj; };

class PointsToAnalysis {
    char pad_0[4];
public:
    unsigned count;                   // 4
    union AddrOf {
        unsigned __int64 value;
        struct { unsigned x : 32; unsigned y : 32; } bits;
    };
private:
    Elem **arr;                       // 8
    void InvalidateAddrOf(AddrOf *a);
};

void PointsToAnalysis::InvalidateAddrOf(AddrOf *a)
{
    for (unsigned i = 0; i < count; i++) {
        FlagsObj *obj = arr[i]->obj;
        if (obj->flags & 8) {
            a[i].bits.x = -1;
            a[i].bits.y = 0;
        }
    }
}
