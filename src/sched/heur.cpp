// Scaling of the scheduler's heuristic values.

// @ 0x100e71b0 exact
unsigned SchHeurVal(unsigned value, int shift)
{
    if (shift >= 0)
        return value << shift;
    return value >> -shift;
}
