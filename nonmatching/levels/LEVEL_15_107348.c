/* USA LEVEL_15.REL and LEVEL_21.REL at 0x107348.
 * Linked with pinned, 792 of 844 bytes.
 * 201 differing words by offset, first difference at +0x8.
 * Recover the callback and transform lifetimes across the exit branch and the
 * one-shot effect path.
 */
typedef struct LaunchState LaunchState;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float basis[9];
    Vec3 position;
} Transform;

typedef struct {
    void (*init)(LaunchState *);
    void (*update)(LaunchState *);
    void (*enter)(LaunchState *);
    void (*leave)(LaunchState *);
    char pad10[0xC];
} StateCallbacks;

typedef struct {
    StateCallbacks *states;
    int count;
} ClassCallbacks;

typedef struct {
    int class_index;
    char pad04[0xBC];
    char transition[1];
} Config;

typedef struct {
    int handler;
    char pad04[0x54];
} RingSlot;

typedef struct {
    RingSlot slots[3];
    unsigned int head;
    unsigned int count;
} Queue;

struct LaunchState {
    char pad00[4];
    int state;
    char pad08[4];
    float progress;
    float step;
    float bend;
    float falloff;
    float factor;
    Vec3 displacement;
    unsigned char effect_started;
    char pad2D[3];
    float fade_start;
    float fade_rate;
    char pad38[4];
    Transform basis;
    Transform rotation;
    Transform transform;
    Transform translated;
    Transform scaled;
    Queue queue;
    Vec3 origin;
    char pad248[0x18];
    float size;
    char pad264[0x1CC];
    Config *config;
    char pad434[0x148];
    float fade;
    char pad580[0x10];
    void *sound;
};

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Listener;

typedef struct {
    char pad00[8];
    float fade, volume, pitch;
    char pad14[0x14];
    float distance;
} SoundParams;

typedef struct SoundObject SoundObject;
typedef struct Voice Voice;

extern ClassCallbacks D_0016FD68[];
extern Vec3 D_002ECBA8;
extern float D_0016FC58[3];
extern float D_002ED9A8;
extern Listener D_00177D78;
extern char D_002F2FE0[];
extern SoundParams D_0015D5C8[];

extern void func_0FD140(void);
extern char *func_0FCE88(Queue *, int, float);
extern void func_0FD100(char *, char *);
extern void func_12B488(int *, int);
extern Voice *func_12B2C0(int, SoundObject *, void *, void **, float, float, float, float);
extern void func_104920(LaunchState *, Vec3 *);
extern void func_104A40(LaunchState *);
extern void func_0EC3A0(Transform *, Transform *, Transform *);
extern void func_0ECE10(int, Transform *, float, float, float);
extern void func_0EC9F8(Transform *, void *, const Transform *, float, float, float);
extern void func_0ECD00(Transform *, void *, const Transform *, float, float, float);

void func_107348(LaunchState *state)
{
    float progress = state->progress + state->step;
    Config *config = state->config;
    StateCallbacks *callbacks;
    float factor, amount, remaining, fade, size;
    SoundObject *sound;
    SoundParams *params;
    void **handle;
    float x, y, z;

    if (1.0f <= progress) {
        state->basis.position.x = state->origin.x + state->displacement.x;
        state->basis.position.y = state->origin.y + state->displacement.y;
        state->basis.position.z = state->origin.z + state->displacement.z;
        callbacks = &D_0016FD68[state->config->class_index].states[state->state];
        if (callbacks->leave)
            callbacks->leave(state);
        state->state = 2;
        callbacks = &D_0016FD68[state->config->class_index].states[2];
        if (callbacks->enter)
            callbacks->enter(state);
        return;
    }

    factor = state->factor;
    amount = progress * factor;
    state->progress = progress;
    remaining = factor - amount;
    if (state->bend * factor <= remaining)
        amount += amount;
    else
        amount = 1.0f - (1.0f - progress) * state->falloff * remaining;

    state->basis.position.x = state->origin.x + state->displacement.x * amount;
    state->basis.position.y = state->origin.y + state->displacement.y * amount;
    state->basis.position.z = state->origin.z + state->displacement.z * amount;
    fade = progress * state->fade_rate + state->fade_start;
    if (0.0f <= fade) {
        if (!state->effect_started) {
            state->effect_started = 1;
            func_0FD100(func_0FCE88(&state->queue, (int)func_0FD140, 0.095238097f),
                        config->transition);
            handle = &state->sound;
            if (handle && *handle)
                func_12B488((int *)handle, 15);

            x = D_00177D78.position.x - state->transform.position.x;
            y = D_00177D78.position.y - state->transform.position.y;
            z = D_00177D78.position.z - state->transform.position.z;
            sound = (SoundObject *)(D_002F2FE0 + 0x12C);
            if (!(*(float *)(D_002F2FE0 + 0x13C) < x * x + y * y + z * z)) {
                params = &D_0015D5C8[15];
                func_12B2C0(15, sound, &state->transform.position, handle,
                            params->volume, params->pitch, params->distance, params->fade);
            }
        }
        func_104920(state, &D_002ECBA8);
        state->fade = 1.0f - fade;
    }

    func_104A40(state);
    func_0EC3A0(&state->transform, &state->rotation, &state->basis);
    size = state->size;
    func_0ECE10(0, &state->transform, size, size, size);
    func_0EC9F8(&state->translated, 0, &state->transform,
                D_0016FC58[0], D_0016FC58[1], D_0016FC58[2]);
    size = D_002ED9A8;
    func_0ECD00(&state->scaled, 0, &state->translated, size, size, size);
}
