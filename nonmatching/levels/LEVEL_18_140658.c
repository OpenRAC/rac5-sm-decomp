/* Updates a DeathTrigger against the player positions and trigger regions.
 * USA LEVEL_18.REL at 0x140658. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_18.REL at 0x140658, 284/292 bytes, 61 differing words, first at
 * +0x24.
 * The second scan calls the region lookup even for a zero player address and
 * uses the region polarity before the actor gate. Reopen with separate loop-
 * index and region-pointer lifetimes.
 */
typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    char pad0[0x30];
    Vector position;
} Player;

typedef struct SC SC;

typedef struct {
    SC *region;
    SC *exclude;
    unsigned char inverted;
    char pad9[3];
    float minY;
} State;

typedef struct {
    char pad0[0x45];
    unsigned char disabled;
    unsigned char skip;
    char pad47[0xD];
    State *state;
} Trigger;

extern Player D_001E4410;
extern Player *func_111AA0(unsigned int index);
extern void *func_17ECA8(SC *region, void *point);
extern void func_036E20(char *player, int state);

void func_140658(Trigger *trigger)
{
    State *state;
    unsigned int i;

    if (trigger->skip) {
        trigger->skip = 0;
        return;
    }

    state = trigger->state;
    if (state->exclude && func_17ECA8(state->exclude, &D_001E4410.position))
        return;
    for (i = 0; i < 2; ++i) {
        Player *player = func_111AA0(i);
        if (player && player->position.y < state->minY)
            func_036E20((char *)player, 0x2C);
    }

    if (state->region) {
        for (i = 0; i < 2; ++i) {
            Player *player = func_111AA0(i);
            void *point = (void *)((unsigned int)player + 0x30);
            if (func_17ECA8(state->region, point) != 0) {
                if (!state->inverted)
                    continue;
            } else if (state->inverted) {
                continue;
            }
            if (trigger->disabled == 0)
                func_036E20((char *)player, 0x2C);
        }
    }
}
