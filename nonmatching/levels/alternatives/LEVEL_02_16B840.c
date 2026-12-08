/* USA threshold selection, split reverse traversal. Pinned GNU EE
 * links 144 of 176 bytes with 20 differing words from +0x1C.
 * Reopen with the separated first decrement and loop continuation.
 * No matching credit.
 */
typedef struct {char pad[0x29];unsigned char count;} Control;
typedef struct {char pad[0x54];Control *control;char *data;} Parent;
typedef struct {char pad[0x14];Parent *parent;char gap[0x43];unsigned char position;} State;
typedef struct {char pad[0x54];State *state;} Obj;
void func_16B840(Obj *o, unsigned char previous, unsigned char current)
{
    State *state = o->state;
    Parent *parent = state->parent;
    unsigned char slot;
    unsigned int count;
    unsigned char *thresholds;

    thresholds = (unsigned char *)parent->data + 0x6A8;
    count = parent->control->count;
    if (previous == current)
        return;
    if (previous < current) {
        slot = state->position + 1;
check_up:
        if (slot >= count || thresholds[slot] > current)
            return;
        state->position = slot;
        ++slot;
        goto check_up;
    } else {
        slot = state->position;
        if (slot == 0 || thresholds[slot] <= current)
            return;
        --slot;
        state->position = slot;
        while (slot != 0 && thresholds[slot] > current) {
            --slot;
            state->position = slot;
        }
    }
}
