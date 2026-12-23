/* RAC5 role
 * Symbol: func_107C20
 * Name: BeginLaunchState
 * Kind: descriptive
 * Subsystem: Giant Clank / States
 * Confidence: medium
 * Behavior: Enters the launch state of a giant robot. It adds the sway
 *   motion to the motion queue when it is not the newest entry, clears the
 *   pending word and looks up the launch preset by its number: none for a
 *   negative one, a built-in one below 6, else a loaded one when it exists.
 *   The delay is that of the settings, or a very long one without a preset.
 *   When there is no delay it starts the first sampler and switches the active
 *   effects on, otherwise it switches the inactive effects on.
 * Evidence: func_0FD140 is the motion that func_0FCE88 adds to a queue of
 *   three and func_0FD100 gives its preset. func_1052F8 arms a sampler with
 *   the preset, func_104B30 applies an effect to a set of parts, and
 *   D_00170FE8 holds the six built-in presets. The class of the robot is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x107C20, LEVEL_21.REL + 0x107C20; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15/21:0x107C20 configures the next launch state and its sampler. */
typedef struct {
    int handler;
    char pad04[0x54];
} RingSlot;

typedef struct {
    RingSlot slots[3];
    unsigned int head;
    unsigned int count;
} Queue;

typedef struct LaunchPreset LaunchPreset;
typedef struct {
    int width, height;
} Dimensions;
typedef struct {
    char pad00[0x3C];
    float inactiveStart;
    float inactiveEnd;
    int preset;
    int count;
    float delay;
    char pad50[4];
    unsigned char wrap;
    char pad55[3];
    float activeStart;
    float activeEnd;
    char pad60[0x60];
    char transition[1];
} Config;

typedef struct {
    char pad00[0xC];
    unsigned char active;
    char pad0D[3];
    float delay;
    int count;
    char pad18[0x114];
    Queue queue;
    char pad23C[0x1F4];
    Config *config;
    char pad434[0x148];
    int pending;
} LaunchState;

struct LaunchPreset {
    int field00;
    Dimensions *dimensions;
    char pad08[0x94];
};

typedef struct {
    int index;
    char pad04[8];
} PresetLookup;

typedef struct {
    char pad00[0x4103C];
    PresetLookup lookup[1024];
} PresetRegistry;

extern LaunchPreset D_00170FE8[];
extern LaunchPreset D_002C2B90[];
extern PresetRegistry D_002A8B58;

extern void func_0FD140(void *out, void *entry, float weight);
extern char *func_0FCE88(Queue *, int, float);
extern void func_0FD100(char *, char *);
extern void func_107BB8(LaunchState *);
extern void func_1052F8(LaunchState *, int, LaunchPreset *, int, int, int, int);
extern void func_104B30(char *, int, float, float);

static __inline__ unsigned char IsNewest(Queue *queue, int handler)
{
    if (queue->count == 0)
        return 0;
    return queue->slots[(queue->head + queue->count - 1) % 3].handler == handler;
}

void func_107C20(LaunchState *state)
{
    Config *config = state->config;
    LaunchPreset *preset;
    int index;

    if (!IsNewest(&state->queue, (int)func_0FD140))
        func_0FD100(func_0FCE88(&state->queue, (int)func_0FD140, 0.095238097f),
                    config->transition);
    state->pending = 0;

    index = config->preset;
    if (index < 0)
        preset = 0;
    else if (index < 6)
        preset = &D_00170FE8[index];
    else {
        index -= 6;
        if (D_002A8B58.lookup[index].index == -1)
            preset = 0;
        else
            preset = &D_002C2B90[index];
    }

    state->delay = preset ? config->delay : 1.0e30f;
    func_107BB8(state);
    if (state->delay <= 0.0f) {
        state->count = 0;
        state->active = 1;
        func_1052F8(state, 0, preset, 0, config->count, config->wrap, 1);
        state->count += config->count;
        func_104B30((char *)state, 3, config->activeStart, config->activeEnd);
    } else {
        state->active = 0;
        func_104B30((char *)state, 0xFC, config->inactiveStart, config->inactiveEnd);
    }
}
