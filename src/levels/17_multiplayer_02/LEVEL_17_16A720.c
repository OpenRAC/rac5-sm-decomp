typedef struct {
    char pad_00[4];
    int primary;
    int alternate;
    char pad_0C[16];
    unsigned char mode;
    unsigned char inhibited;
} EntryState;

typedef struct {
    char pad_00[0x58];
    EntryState *state;
} Entry;

int func_16A720(const Entry *entry)
{
    const EntryState *state = entry->state;
    struct { unsigned char allowed; } result;

    if (!state->mode)
        return state->primary == 0;

    result.allowed = 0;
    if (!state->primary || !state->alternate) {
        if (!state->inhibited)
            result.allowed = 1;
    }
    return result.allowed;
}
