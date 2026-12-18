// Hash of a metadata token into the 1000 buckets of the class graph.
// @ 0x1013ca00 exact
unsigned ooHashToken(unsigned token)
{
    return token % 1000;
}
