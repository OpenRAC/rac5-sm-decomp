/* RAC5 role
 * Symbol: func_035C68
 * Name: UpdateActorExhausts
 * Kind: descriptive
 * Subsystem: Player / Attached effects
 * Confidence: medium
 * Behavior: Updates the two exhaust effects of an actor. For each side it
 *   takes the matrix of one joint and turns it a quarter so that the joint's
 *   old up axis becomes the forward axis. On the first call it creates the
 *   attached effects, and on every call it points them at the matrix and
 *   advances them. It then emits one spark at the joint with random life,
 *   size, spin and a random direction inside a 45 degree cone around the up
 *   axis.
 * Evidence: func_083888 fills the matrix of a joint, func_0EF808 creates the
 *   effects of a configuration and func_0EF948 advances one of them.
 *   func_12C0A0 rotates the random local vector by the matrix and func_0EB5D8
 *   is the spark emitter used by other effects. That the joints are exhausts
 *   is inferred from the use, and the meaning of the integer arguments of the
 *   emitter is not known.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x035D78
 */

/* LEVEL_02.REL:0x035D78 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0x2C];
    unsigned int count;
} EffectConfig;

typedef struct {
    char pad00[0x40];
    Matrix *source;
} Effect;

typedef struct {
    char pad00[0x6C];
    Effect *effects[16];
    char padAC;
    unsigned char started;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Actor;

extern const int D_00222A30[2];
extern const EffectConfig D_00222A50;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float func_083888(Actor *actor, Matrix *out, int joint);
extern int func_0EF808(Effect **out, const EffectConfig *config, Matrix *source, int a, int b, int c);
extern void func_0EF948(Effect *effect);
extern void func_12C0A0(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_0EB5D8(int kind, Vec4 *position, Vec4 *direction, float life, float rotation, float width, float height,
                        float spin, float f5, unsigned int color, float alpha, int a, int b, float f7, int c, int d, int e,
                        unsigned int mask);

static __inline__ float RandomFloat(float limit)
{
    return (float)rand() * 4.656612873077393e-10f * limit;
}

static __inline__ float RandomRange(float low, float high)
{
    return RandomFloat(high - low) + low;
}

static __inline__ void EmitSpark(Matrix *source, Vec4 *direction, unsigned int color, float life, float size, float spin, unsigned int mask)
{
    func_0EB5D8(0, &source->position, direction, life, 0.0f, size, size, spin, 0.0f, color, 1.0f, 1, 5, 0.0f, 1, 0, 0, mask);
}

void func_035C68(Actor *actor)
{
    State *state = actor->state;
    unsigned int i;
    unsigned int j;
    Matrix matrix;
    Vec4 up;
    Vec4 direction;
    Effect **effects;
    Vec3 local;
    float life, size, spin, tilt, speed, heading, radius;

    for (i = 0; i < 2; i++) {
        effects = &state->effects[i * D_00222A50.count];
        func_083888(actor, &matrix, D_00222A30[i]);
        up.x = matrix.up.x;
        up.y = matrix.up.y;
        up.z = matrix.up.z;
        matrix.up.x = -matrix.forward.x;
        matrix.up.y = -matrix.forward.y;
        matrix.up.z = -matrix.forward.z;
        matrix.forward.x = up.x;
        matrix.forward.y = up.y;
        matrix.forward.z = up.z;
        if (!state->started)
            func_0EF808(effects, &D_00222A50, &matrix, 1, 1, 1);
        for (j = 0; j < D_00222A50.count; j++) {
            Effect *effect = effects[j];

            if (effect) {
                effect->source = &matrix;
                func_0EF948(effect);
            }
        }

        life = RandomRange(0.1f, 0.15f);
        size = RandomRange(4.0f, 6.0f);
        spin = RandomRange(-(0.41887906f * STEP), (0.41887906f * STEP));
        direction.w = 1.0f;
        tilt = RandomRange(-0.7853982f, 0.7853982f);
        speed = RandomRange((3.0f / 100.0f), (0.083333336f * STEP));
        heading = RandomFloat(2.0f) * 3.1415927f;
        local.x = cosf(heading);
        local.z = sinf(heading);
        radius = sinf(tilt) * speed;
        local.x *= radius;
        local.z *= radius;
        local.y = cosf(tilt) * speed;
        func_12C0A0((Vec3 *)&direction, &matrix, &local);
        EmitSpark(&matrix, &direction, 0xFF204080, life, size, spin, 0xFFFFFFFF);
    }
    state->started = 1;
}
