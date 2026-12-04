/* USA LEVEL_15.REL and LEVEL_21.REL at 0x107DF0.
 * Linked with pinned, 716 of 712 bytes.
 * 89 differing words by offset, first difference at +0xCC.
 * Trace the state descriptors that yield callback slot +8 and recover the
 * caller's typed state layout.
 */
typedef struct LaunchState LaunchState;

typedef struct {
    void (*first)(LaunchState *);
    void (*second)(LaunchState *);
    void (*enter)(LaunchState *);
    void (*leave)(LaunchState *);
    char pad10[0xC];
} StateCallbacks;

typedef struct {
    StateCallbacks *states;
    char pad04[4];
} ClassCallbacks;

typedef struct {
    int class_index;
    char pad04[0x38];
    float inactive_start;
    float inactive_end;
    int preset;
    int count;
    char pad4C[4];
    float delay;
    unsigned char wrap;
    char pad55[3];
    float active_start;
    float active_end;
} Config;

typedef struct {
    int field00;
    void *dimensions;
    char pad08[0x94];
} LaunchPreset;

typedef struct {
    int index;
    char pad04[8];
} PresetLookup;

typedef struct {
    char pad00[0x4103C];
    PresetLookup lookup[1024];
} PresetRegistry;

struct LaunchState {
    char pad00[4];
    int state;
    char pad08[4];
    unsigned char waiting;
    unsigned char repeated;
    char pad0E[2];
    float wait;
    int count;
    float repeat_time;
    char pad1C[0x20];
    float position[12];
    float rotation[12];
    float transform[12];
    float translated[12];
    float scaled[12];
    char pad12C[0x134];
    float size;
    float progress;
    float limit;
    char pad26C[0x19C];
    int stopped;
    char pad40C[0x24];
    Config *config;
};

extern ClassCallbacks D_0016FD68[];
extern float D_002ECBA8[];
extern float D_0016FC58[3];
extern float D_002ED9A8;
extern LaunchPreset D_00170FE8[6];
extern LaunchPreset D_002C2B90[];
extern PresetRegistry D_002A8B58;

extern void func_104AB8(void *, void *);
extern void func_0EC3A0(float *, float *, float *);
extern void func_0ECE10(int, float *, float, float, float);
extern void func_0EC9F8(float *, void *, const float *, float, float, float);
extern void func_0ECD00(float *, void *, const float *, float, float, float);
extern void func_104B30(LaunchState *, int, float, float);
extern void func_1052F8(LaunchState *, int, LaunchPreset *, int, int, int, int);
extern void func_107BB8(LaunchState *);
extern void func_107B70(LaunchState *);

void func_107DF0(LaunchState *state)
{
    Config *config = state->config;
    StateCallbacks *callbacks;
    LaunchPreset *preset;
    int index;
    float size;

    func_104AB8(state, D_002ECBA8);
    func_0EC3A0(state->transform, state->rotation, state->position);
    size = state->size;
    func_0ECE10(0, state->transform, size, size, size);
    func_0EC9F8(state->translated, 0, state->transform,
                D_0016FC58[0], D_0016FC58[1], D_0016FC58[2]);
    size = D_002ED9A8;
    func_0ECD00(state->scaled, 0, state->translated, size, size, size);
    if (0.0f < state->limit && state->limit <= state->progress) {
        callbacks = D_0016FD68[state->config->class_index].states;
        if (callbacks[state->state].leave)
            callbacks[state->state].leave(state);
        state->state = 1;
        callbacks = D_0016FD68[state->config->class_index].states;
        if (callbacks[1].enter)
            callbacks[1].enter(state);
        return;
    }

    if (!state->stopped) {
        if (state->waiting) {
            state->waiting = 0;
            state->wait = config->delay;
            func_104B30(state, 0xFC, config->inactive_start, config->inactive_end);
        }
        state->wait -= 1.0f;
        if (state->wait <= 0.0f) {
            state->waiting = 1;
            index = config->preset;
            if (index < 0) {
                preset = 0;
            } else if (index < 6) {
                preset = &D_00170FE8[index];
            } else {
                index -= 6;
                preset = D_002A8B58.lookup[index].index == -1 ? 0 : &D_002C2B90[index];
            }
            func_1052F8(state, 0, preset, state->count, config->count, config->wrap, 1);
            state->count += config->count;
            func_107BB8(state);
            func_104B30(state, 3, config->active_start, config->active_end);
        }
    }
    if (!state->waiting) {
        state->repeat_time -= 1.0f;
        if (state->repeat_time < 0.0f) {
            if (state->repeated)
                func_107BB8(state);
            else
                func_107B70(state);
        }
    }
}
