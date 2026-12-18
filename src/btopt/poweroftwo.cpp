class btopt {
    int isPowerOfTwo(unsigned __int64 n);
};

// 1 when exactly one bit is set.
// @ 0x10044730 forced 0,1,3,4,2
int btopt::isPowerOfTwo(unsigned __int64 n)
{
    if (n && !(n & (n - 1)))
        return 1;
    return 0;
}
