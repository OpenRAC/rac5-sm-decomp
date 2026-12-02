/* USA LEVEL_16.REL 0x14D168, 604-byte body.
 * Measured pinned links 608 bytes with 41 differing words.
 * The first differing byte is at +0x28.
 * Trace the event slot reload and the lifetime of the second object pointer across the spatial checks.
 */
typedef struct {
    char prefix[0x30];
    float position[3];
} Actor;

typedef struct {
    Actor *actor;
    char padding04[4];
    unsigned int index;
} Event;

typedef struct {
    void *primary;
    void *secondary;
} Regions;

typedef struct {
    char prefix[0x40b];
    unsigned char ticks[2];
    unsigned char mode[2];
    char padding40f;
    float opacity[2];
} State;

typedef struct {
    char prefix[0x54];
    Regions *regions;
    State *state;
} Obj;

extern int func_0763F8(void *region, float *point);

void func_14D168(Obj *obj, Event *event)
{
    Regions *regions = obj->regions;
    State *state = obj->state;
    unsigned int index;
    int inside;
    unsigned char mode;

    if (regions->primary == 0)
        return;

    inside = func_0763F8(regions->primary, event->actor->position);
    if (!inside && regions->secondary)
        inside = func_0763F8(regions->secondary, event->actor->position);

    index = event->index;
    mode = state->mode[index];
    if (mode == 0) {
        State *current = obj->state;
        if (inside) {
            current->opacity[index] = 255.0f;
            current->mode[index] = 1;
        } else {
            current->opacity[index] = 0.0f;
            current->mode[index] = 2;
        }
        return;
    }

    if (inside) {
        if (mode == 2 || mode == 4) {
            ++state->ticks[index];
            if (state->ticks[event->index] >= 30) {
                state->mode[event->index] = 3;
                state->ticks[event->index] = 0;
            }
        } else {
            state->ticks[index] = 0;
        }
    } else {
        if (mode == 1 || mode == 3) {
            ++state->ticks[index];
            if (state->ticks[event->index] >= 30) {
                state->mode[event->index] = 4;
                state->ticks[event->index] = 0;
            }
        } else {
            state->ticks[index] = 0;
        }
    }

    index = event->index;
    mode = state->mode[index];
    if (mode == 3) {
        state->opacity[index] += 8.5f;
        index = event->index;
        if (255.0f <= state->opacity[index]) {
            obj->state->opacity[index] = 255.0f;
            obj->state->mode[index] = 1;
        }
    } else if (mode == 4) {
        state->opacity[index] -= 8.5f;
        index = event->index;
        if (state->opacity[index] <= 0.0f) {
            obj->state->opacity[index] = 0.0f;
            obj->state->mode[index] = 2;
        }
    }
}
