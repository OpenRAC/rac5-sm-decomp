/* Set the flag of every entry in the object state. */
typedef struct {
    char pad00[5];
    unsigned char enabled;
} Entry;

typedef struct {
    char pad00[4];
    unsigned int count;
    char pad08[0x10];
    Entry *entries[0];
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Object;

void func_174B98(Object *object, int enabled)
{
    State *state = object->state;

    if (state->count != 0) {
        unsigned int i = 0;
        Entry **entry = state->entries;

        do {
            (*entry++)->enabled = enabled;
            ++i;
        } while (i < state->count);
    }
}
