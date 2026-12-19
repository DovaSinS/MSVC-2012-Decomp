class btopt {
    char field_0[0x20];
    unsigned short count;
    unsigned short BtOptimalSplit(unsigned short kind);
    short BtEstimateSplitCodeCost();
};

// Estimates the cost of splitting a bit test in two: -1 not worth it, 1 the second way is smaller.
// @ 0x100436b0 forced 0,3,5,6,1,2,4
short btopt::BtEstimateSplitCodeCost()
{
    unsigned short first = BtOptimalSplit(0);
    unsigned short second = BtOptimalSplit(1);
    if (count <= first && count <= second)
        return -1;
    if (first > second)
        return 1;
    return 0;
}
