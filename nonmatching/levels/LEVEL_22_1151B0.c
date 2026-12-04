/* USA LEVEL_22.REL, 0x1151B0. AirRacePickupBoost active update.
 * Pinned GNU EE and SN link.
 * Both placements link 1132/1116 bytes with 275 differing words from +0x4.
 * The first fmodf call is shifted.
 * Review the position-copy scheduling and effect bank layout, then align the named calls and local bindings.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float axes[12];
    Vec3 position;
    float w;
} Mat4;

typedef struct {
    char pad00[0x5C];
    void *effect_source;
    char pad60[0x6C];
    char effect_basis[0x30];
    float phase;
    float frame0;
    float frame1;
    float pending_time;
    unsigned char emit;
    unsigned char blocked;
    char pad10E[0xA];
    float distance_sq;
} BoostState;

typedef struct {
    Mat4 transform;
    char pad40[5];
    unsigned char mode;
    char pad46[0x12];
    BoostState *state;
    char pad5C[0xC];
    unsigned int color;
} Actor;

typedef struct {
    char pad00[0x14];
    float ratios[4];
} Sound;

typedef struct {
    void *source;
    char pad04[4];
    char *basis;
} EffectArgs;

typedef struct {
    char pad00[0x3A4];
    Sound *sound;
    char pad3A8[4];
    void *effect0;
    char pad3B0[8];
    void *effect1;
} SharedEffects;

typedef struct {
    char pad00[0x10];
    float step;
} EffectTuning;

typedef struct {
    char pad00[0x108];
    unsigned short state;
} GameState;

extern Mat4 D_002E77E4;
extern Vec3 D_001752D8;
extern SharedEffects D_002E7480;
extern EffectArgs D_002E7840;
extern EffectTuning D_001663F0;
extern void *D_002E7828;
extern char D_002E7430[];
extern GameState D_00186D40;
extern unsigned char D_00166438;
extern unsigned char D_0016645A;
extern unsigned char D_0016645B;
extern unsigned int D_00166460;
extern unsigned int D_00153338;

extern float fmodf(float value, float period);
extern float sinf(float value);
extern void func_0FD6F8(Mat4 *out, Mat4 *left, Mat4 *right);
extern void func_113FF8(Actor *actor);
extern void func_144CC8(void *effect, EffectArgs *args, int frames);
extern void func_0E8160(void *effect, Vec3 *position, char *data);
extern void func_147198(void *effect, BoostState *state, unsigned int count);
extern void func_113A88(Actor *actor);
extern int func_018848(float radius, Actor **results, int capacity, Vec3 *position,
                       int first_kind, int second_kind, int mask, int flags);
extern void func_0733A8(Actor *actor, int sound, void **handle, int loop, int channel,
                        int effect, unsigned char priority, int positional,
                        float first, float second, float third, float fourth);
extern void func_113BC0(Actor *actor, unsigned char old_mode, unsigned char new_mode);

void func_1151B0(Actor *actor)
{
    BoostState *state = actor->state;
    Vec3 saved;
    Actor *nearby[2];
    float mix;
    float inverse;
    float shade;
    unsigned int tone;
    unsigned int red;
    unsigned int alpha;

    state->phase = fmodf(state->phase + 1.0f, 20.01f);
    state->frame0 = fmodf(state->phase + 1.0f, 64.8f);
    state->frame1 = fmodf(state->phase + 1.0f, 64.8f);
    mix = sinf((state->phase * 6.283185307179586f) / 20.01f) * 0.5f + 0.5f;
    inverse = 1.0f - mix;
    shade = inverse * 128.0f;
    red = (unsigned int)(int)(shade + mix * 255.0f);
    tone = (unsigned int)(int)(shade + mix * 64.0f);
    alpha = (unsigned int)(int)(inverse * 255.0f + mix * 255.0f);
    actor->color = (red << 24) | (tone << 16) | (tone << 8) | alpha;

    saved = actor->transform.position;
    actor->transform.position = D_001752D8;
    func_0FD6F8(&actor->transform, &actor->transform, &D_002E77E4);
    actor->transform.position = saved;

    if (state->emit != 0) {
        if (D_00166438 != 0)
            func_113FF8(actor);
        state->pending_time += 2.0f;
        if (state->blocked == 0 && 0.0f < state->pending_time) {
            do {
                int step;
                D_002E7840.source = state->effect_source;
                step = (int)(D_001663F0.step + D_001663F0.step);
                D_002E7840.basis = state->effect_basis;
                func_144CC8(D_002E7480.effect1, &D_002E7840, step);
                state->pending_time -= (float)step;
            } while (state->blocked == 0 && 0.0f < state->pending_time);
        }
        if (D_0016645A != 0 && state->distance_sq < 256.0f &&
            (float)(D_00153338 % 120u) < 18.0f) {
            func_0E8160(D_002E7828, &actor->transform.position, D_002E7430);
        }
        if (D_0016645B != 0 && state->distance_sq < 256.0f && D_00153338 % 120u == 0)
            func_147198(D_002E7480.effect0, state, D_00166460);
        state->emit = 0;
    }

    func_113A88(actor);
    if (func_018848(5.0f, nearby, 2, &actor->transform.position, 0x469, 0x41, 10, 1) > 0) {
        Sound *sound = D_002E7480.sound;
        if (sound != 0) {
            func_0733A8(actor, (int)sound, 0, 0, 0, 0, 0, 1, sound->ratios[0],
                        sound->ratios[1], sound->ratios[2], sound->ratios[3]);
        }
        func_147198(D_002E7480.effect0, state, 8);
        if (D_00186D40.state != 5)
            func_113BC0(actor, actor->mode, 2);
    }
}
