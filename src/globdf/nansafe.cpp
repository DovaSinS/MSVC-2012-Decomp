// The float compare a data-flow assertion may use when NaNs must be kept in mind.

// @ 0x101a9730 forced 0,5,6,1,4,2,3
unsigned long GdfGetNaNSafeFloatAssertion(unsigned long opcode, int nanSafe)
{
    if (!nanSafe) {
        if (opcode > 0x542 || opcode == 0x53f)
            return 0x4f6;
        return 0x540;
    }
    return opcode;
}
