#pragma once

namespace TypeSystem {
class Builder {
public:
    Builder();
    int field_0; // Type optimization enabled (!NoTypeOpt).
    int field_4, field_8, field_c, field_10, field_14, field_18;
    const char *GetString(const char *&cursor);
};
}
