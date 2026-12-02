/* USA LEVEL_01.REL, gnu-ee-trial-divpad / gnu-ee-trial, -O2 -G0.
 * 560/616 linked bytes, 137 differing words, first difference +0x0.
 * Reopening condition: Resolve the argument contract of the zero-return helper, then revisit the two exit paths and collision scratch layout.
 */

/* Spitfire update. A hit on the owner's object permits continued travel. */
typedef struct SpitfirePoint {
    float x, y, z;
} SpitfirePoint;

typedef struct SpitfireTarget SpitfireTarget;
typedef struct SpitfireEmitterConfig SpitfireEmitterConfig;

typedef struct SpitfireOwner {
    char pad_00[0x59C];
    SpitfireTarget *object;
} SpitfireOwner;

typedef struct SpitfireState {
    SpitfireOwner *owner;
    SpitfirePoint direction;
    float spread;
    SpitfirePoint rotated;
    float step;
} SpitfireState;

typedef struct Spitfire {
    char pad_00[0x20];
    SpitfirePoint forward;
    char pad_2C[4];
    SpitfirePoint position;
    char pad_3C[0x1C];
    SpitfireState *state;
    char pad_5C[0x14];
    float timer;
} Spitfire;

typedef struct SpitfireHit {
    char contact_data[0x10];
    SpitfireTarget *target;
    int kind;
} SpitfireHit;

extern int D_00208D5C;
extern const SpitfireEmitterConfig D_00208D60;
extern int func_020CE0(float length, float *distance, SpitfireHit *hit,
                       const SpitfirePoint *position, const SpitfirePoint *direction,
                       int flags, int option_a, int option_b);
extern void func_1B0C00(Spitfire *object);
extern void func_07C670(Spitfire *object, int mode);
extern void func_1B1E28(int emitter, const SpitfireEmitterConfig *config,
                       const SpitfirePoint *position, const SpitfirePoint *forward,
                       SpitfirePoint *rotated, float spread);
extern float cosf(float value);
extern float sqrtf(float value);
extern void func_129450(SpitfirePoint *out, const SpitfirePoint *in,
                        const SpitfirePoint *axis, float sine, float cosine);
extern int func_1B0EC8(char *object);
extern int func_1B0F68(void);

void func_1B0998(Spitfire *object)
{
    SpitfireState *state = object->state;
    SpitfireHit hit;
    float distance;
    float step;
    unsigned int i;

    if (func_020CE0(state->step, &distance, &hit, &object->position,
                    &state->direction, 0x28, 0, 0)) {
        if (hit.kind != 2 || hit.target != state->owner->object) {
            func_1B0C00(object);
            func_07C670(object, 1);
            return;
        }
    }
    step = state->step;
    object->position.x += state->direction.x * step;
    object->position.y += state->direction.y * step;
    object->position.z += state->direction.z * step;
    for (i = 0; i < 3; ++i) {
        float cosine, sine;

        func_1B1E28(D_00208D5C, &D_00208D60, &object->position, &object->forward,
                    &state->rotated, state->spread);
        cosine = cosf(2.0943952f);
        sine = sqrtf(1.0f - cosine * cosine);
        func_129450(&state->rotated, &state->rotated, &object->forward, sine, cosine);
    }
    if (func_1B0EC8((char *)object) && object->timer > 5.0000997f)
        object->timer = 5.0000997f;
    object->timer -= 1.0f;
    if (object->timer <= 0.0f || func_1B0F68()) {
        func_1B0C00(object);
        func_07C670(object, 1);
    }
}
