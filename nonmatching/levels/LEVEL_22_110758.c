/* USA LEVEL_22.REL, 0x110758. AirRaceMine update.
 * Pinned GNU EE and SN link.
 * Both placements link 1092/1148 bytes with 280 differing words from +0x0.
 * The named sqrtf call is shifted.
 * Recover the four-state branch layout and square-root fallback before reviewing the local bindings.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float radius;
    char pad04[8];
    unsigned char response;
} BoardConfig;

typedef struct {
    char pad00[0x148];
    Vec3 direction;
    char pad154[0x8C];
    struct Actor *target;
    char pad1E4[0xC];
    unsigned int frame;
    float best;
    char pad1F8[4];
    unsigned char pending;
    char pad1FD[7];
    float push;
    float envelope;
} BoardState;

typedef struct Actor {
    char pad00[0x30];
    Vec3 position;
    char pad3C[9];
    unsigned char mode;
    char pad46[0xE];
    BoardConfig *config;
    BoardState *state;
    char pad5C[0x14];
    float elapsed;
} Actor;

extern char D_00186D40[];
extern unsigned char D_001660CC;
extern Actor *D_001668A4;

extern void func_111620(Actor *actor);
extern void func_111848(Actor *actor);
extern void func_112560(Actor *actor);
extern void func_1111C8(Actor *actor);
extern void func_110BD8(Actor *actor);
extern void func_1119E8(Actor *actor);
extern int func_018848(float radius, Actor **results, int capacity, Vec3 *position,
                       int first_kind, int second_kind, int mask, int flags);
extern int func_06C1E0(Actor *actor, unsigned int color, unsigned char amount, int flags);
extern void func_0571F8(float value);
extern void func_110C60(Actor *actor);
extern void func_110DF8(Actor *actor, unsigned char old_mode, unsigned char new_mode);
extern void func_057228(float *value, int slot);
extern int func_057E78(unsigned int *frame);
extern int func_131A08(Actor *controller, float *out, int keep);
extern int func_131A98(int controller);
extern float sqrtf(float value);

static __inline__ float unit_range(float value)
{
    if (0.0f <= value) {
        if (1.0f < value)
            return 1.0f;
        return value;
    }
    return 0.0f;
}

static __inline__ void update_pending(Actor *actor, BoardState *state)
{
    if (state->pending != 0) {
        func_1111C8(actor);
        state->pending = 0;
    }
}

void func_110758(Actor *actor)
{
    BoardConfig *config = actor->config;
    BoardState *state = actor->state;
    Actor *results[2];
    unsigned int mode;

    if (config == 0 || state == 0 || !D_00186D40 || D_001660CC != 0)
        return;

    func_111620(actor);
    mode = actor->mode;
    switch (mode) {
    case 1:
        func_111848(actor);
        func_112560(actor);
        state->envelope = 1.0f;
        update_pending(actor, state);
        func_110BD8(actor);
        func_1119E8(actor);
        if (func_018848(config->radius, results, 2, &actor->position, 0x469, 0x41, 10, 1) > 0) {
            state->target = results[0];
            func_110DF8(actor, actor->mode, config->response == mode ? 2 : 3);
        }
        break;

    case 2:
        func_06C1E0(actor, 0xFF0000FFu, 1, 0);
        state->envelope = unit_range((3.0f - (actor->elapsed + actor->elapsed)) / 3.0f);
        update_pending(actor, state);
        func_110BD8(actor);
        func_1119E8(actor);
        func_0571F8((actor->elapsed / 3.0f) * 0.25f);
        if (3.0f < actor->elapsed) {
            func_110C60(actor);
            func_110DF8(actor, actor->mode, 4);
        }
        break;

    case 3:
        if (D_001668A4 == 0 || D_001668A4->mode == 6) {
            func_110DF8(actor, 3, 4);
            break;
        }
        if (actor->elapsed < 0.6f) {
            float push[3];
            float scale = state->push * (1.0f - actor->elapsed / 0.6f);
            scale /= sqrtf(state->direction.x * state->direction.x +
                           state->direction.y * state->direction.y +
                           state->direction.z * state->direction.z);
            push[0] = scale * state->direction.x;
            push[1] = scale * state->direction.y;
            push[2] = scale * state->direction.z;
            if (push[1] < 0.0f)
                push[1] = 0.0f;
            func_057228(push, 2);
        }
        if (actor->elapsed < 3.0f)
            func_0571F8(actor->elapsed / 3.0f);
        state->envelope = unit_range((0.6f - (actor->elapsed + actor->elapsed)) / 0.6f);
        update_pending(actor, state);
        func_110BD8(actor);
        if (0.6f < actor->elapsed && 3.0f < actor->elapsed)
            func_110DF8(actor, actor->mode, 4);
        break;

    case 4:
        if (func_057E78(&state->frame) != 0 || func_131A08(0, &state->best, 0) != 0 ||
            func_131A98(0) != 0) {
            func_110DF8(actor, actor->mode, 1);
        }
        break;
    }
}
