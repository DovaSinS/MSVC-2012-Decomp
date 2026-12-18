struct INTERVAL {
    __int64 low;
    __int64 high;
    __int64 cost;
};
class btopt {
    char field_0[8];
    __int64 high;
    __int64 low;
    int getIntervalCost(INTERVAL interval);
};

// A test against one end of a range costs two instructions, any other three.
// @ 0x100438c0 forced 0,1,2,3,4,5,7,6,8
int btopt::getIntervalCost(INTERVAL interval)
{
    if (interval.low == interval.high || interval.low == low || interval.high == high)
        return 2;
    return 3;
}
