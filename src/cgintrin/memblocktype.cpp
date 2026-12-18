// Sorts the size of a block operation into the classes that get different code.
// @ 0x10153800 forced 0,2,3,4,5,16,1,15,6,7,8,10,11,12,13,9,14
int CgiGcpuClassifyMemBlockType(unsigned __int64 size)
{
    if (size == 0)
        return 5;
    if (size <= 0x80)
        return 1;
    if (size <= 0x84)
        return 2;
    if (size <= 0x10000)
        return 3;
    return 4;
}
