struct DATABUF {
    void Write(const char *p, unsigned n);
};

// The header of a method's exception table: a fat section (0x41) with 24 bytes for each clause.
// @ 0x100c4be0 exact
void WvmEmitEITHeader(unsigned count, DATABUF *buf)
{
    unsigned header = (count * 24 + 4) << 8 | 0x41;
    buf->Write((const char *)&header, sizeof header);
}
