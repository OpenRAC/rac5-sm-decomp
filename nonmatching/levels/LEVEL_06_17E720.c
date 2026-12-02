/* USA Lvl06MapCutscene initializer. The pinned compiler links 784
 * bytes against 776, with 138 differing words from +0x48. Retry when
 * the per-slot relocation result and loop pointer lifetimes are recovered.
 */

typedef struct {
    char pad00[0x40];
    void *descriptor;
    char pad44[0x0F];
    unsigned char flags53;
    char pad54[0x0D];
    unsigned char flags61;
} Target;

typedef struct {
    Target *main[4];
    Target *actors[6];
    Target *links[3];
    Target *camera;
    char pad38[0x18];
    Target *first_trigger;
    Target *second_trigger;
    char pad58[4];
    unsigned char ready;
} CutsceneState;

typedef struct {
    char pad00[0x46];
    unsigned char active;
    char pad47[0x0D];
    CutsceneState *state;
    char pad58[0x0C];
    unsigned int flags;
} Cutscene;

extern char *D_001F5994;
extern unsigned int func_0258B8(int field, int mask);
extern void func_07D740(Target *object);
extern void func_07CE78(Target *object);
extern void func_0E8808(int index);

static __inline__ int relocate(Target **slot)
{
    unsigned int offset = (unsigned int)*slot;
    if (offset == 0)
        return 0;
    *slot = (Target *)(D_001F5994 + offset);
    return 1;
}

static __inline__ int relocate_actor(Target **slot)
{
    Target *object;
    unsigned int offset = (unsigned int)*slot;

    if (offset == 0)
        return 0;
    object = (Target *)(D_001F5994 + offset);
    if (object->descriptor != 0) {
        *slot = object;
        return 1;
    }
    *slot = 0;
    return 0;
}

int func_17E720(Cutscene *object)
{
    CutsceneState *state = object->state;
    unsigned int i;

    if (!relocate(&state->main[0]))
        return 0;
    if (!relocate(&state->main[1]))
        return 0;
    if (!relocate(&state->main[2]))
        return 0;
    if (!relocate(&state->main[3]))
        return 0;
    if (!relocate_actor(&state->camera))
        return 0;

    for (i = 0; i < 6; ++i) {
        if (!relocate(&state->actors[i]))
            return 0;
        if (i < 3 && !relocate(&state->links[i]))
            return 0;
    }
    if (!relocate_actor(&state->first_trigger))
        return 0;
    if (!relocate_actor(&state->second_trigger))
        return 0;

    state->main[1]->flags61 &= ~1;
    state->main[2]->flags61 &= ~1;
    state->main[3]->flags61 &= ~1;

    if (func_0258B8(0x31, 0xFF)) {
        Target **actor = state->actors;

        func_07D740(state->main[0]);
        state->main[0]->flags61 &= ~1;
        func_07D740(state->main[1]);
        func_07D740(state->main[2]);
        func_07D740(state->main[3]);

        for (i = 0; i < 6; ++i) {
            func_07D740(*actor);
            (*actor)->flags61 &= ~1;
            if (i < 3) {
                func_07CE78(state->links[i]);
                state->links[i]->flags53 &= ~1;
            }
            ++actor;
        }
        object->flags |= 0x10;
    }
    object->active = 0;
    state->ready = 1;
    func_0E8808(0xD);
    return 1;
}
