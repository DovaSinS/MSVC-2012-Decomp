enum MulOp { MUL_8 = 8, MUL_9, MUL_A, MUL_B, MUL_C, MUL_D };

// The kind of LEA that multiplies by a small constant.
// @ 0x10195f00 forced 0,1,9,11,2,3,7,4,5,6,8,10
MulOp MsFindLea(__int64 factor)
{
    switch ((int)factor) {
    case 2:
        return MUL_8;
    case 3:
        return MUL_9;
    case 4:
        return MUL_A;
    case 5:
        return MUL_B;
    case 8:
        return MUL_C;
    default:
        return MUL_D;
    }
}
