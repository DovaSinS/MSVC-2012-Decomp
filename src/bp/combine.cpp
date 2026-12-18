// Dempster-Shafer combination of two branch probability estimates.
// @ 0x10083220 exact
double DSCombine(double a, double b)
{
    return a * b / (a * b + (1.0 - a) * (1.0 - b));
}
