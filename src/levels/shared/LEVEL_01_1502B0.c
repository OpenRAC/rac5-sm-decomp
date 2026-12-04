/* Release the initialized Blitz gun shot particle record. */
typedef struct {
    char pad00[0x20];
    unsigned int active;
    char particles[0x3C];
} ShotState;

typedef struct {
    char pad00[0x58];
    ShotState *state;
} Shot;

extern void func_06E400(char *record);

void func_1502B0(Shot *shot)
{
    ShotState *state = shot->state;

    if (state->active != 0)
        func_06E400(state->particles);
}
