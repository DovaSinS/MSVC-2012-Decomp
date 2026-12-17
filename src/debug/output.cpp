// Choose the debug output destination.
struct _iobuf;

struct DbState {
    char pad[0x6e4];
    int flag;
};
extern __declspec(thread) DbState tls_8;         // debug state, TLS offset 8
extern __declspec(thread) _iobuf *tls_9878;     // current output stream

int __fastcall dboutputToBuffer(_iobuf *, unsigned short const *);
int __fastcall DbOutputToFile(_iobuf *, unsigned short const *);

// @ 0x101c0530 open schedule: the original moves the text into edx before loading the stream into ecx
int __fastcall dboutputToDbOutputStream(unsigned short const *s)
{
    DbState *state = &tls_8;
    unsigned short const *text = s;
    if (state && state->flag) {
        _iobuf *stream = tls_9878;
        return dboutputToBuffer(stream, text);
    }
    {
        _iobuf *stream = tls_9878;
        return DbOutputToFile(stream, text);
    }
}
