// Compiler diagnostic message tables.
// The public names encode the text pointer as `unsigned short *` (PAG); keep that spelling so the symbols match.
#include "fleet/tuple_s084.h"

typedef unsigned short MsgChar;

struct _message {
    unsigned id;
    MsgChar *text;
};

extern _message __MSGTAB[];
extern MsgChar g_100163bc[];

void preload_msgs();
MsgChar *__fastcall get_msg(int, int);

// @ 0x101edd10 exact
MsgChar *__fastcall __NMSG_FIND(unsigned id)
{
    _message *entry = __MSGTAB;
    while (entry->id && entry->id != id)
        ++entry;
    return entry->text;
}

// @ 0x101edd30 exact
MsgChar *__fastcall __NMSG_TEXT(unsigned id)
{
    preload_msgs();
    MsgChar *text = __NMSG_FIND(id);
    return text ? text : g_100163bc;
}

// @ 0x101edd50 open frame: the original builds an 8-byte-aligned ebp frame and calls get_msg; the build tail-calls it
MsgChar *__fastcall get_err(int errnum, int flags)
{
    preload_msgs();
    return get_msg(errnum, flags);
}
