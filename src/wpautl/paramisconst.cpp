struct tagCONSTPARAMINFO {
    unsigned char number;
    char field_1[0x17];
};
extern int g_103fa1b0;

// 1 when a parameter is in a function's list of parameters that are always the same constant.
// @ 0x1013bd50 forced 0,1,2,8,9,3,6,4,5,7
int WpaParamIsConstProped(unsigned number, tagCONSTPARAMINFO *info)
{
    if (g_103fa1b0 == 1 || number == 0xff || !info)
        return 0;
    unsigned char i = 0;
    while (info[i].number != number && info[i].number)
        i++;
    return info[i].number == number;
}
