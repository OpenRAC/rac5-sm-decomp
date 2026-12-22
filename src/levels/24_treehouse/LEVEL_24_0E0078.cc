/* RAC5 role
 * Symbol: func_0E0078
 * Name: InitConeParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Fills in a new particle from its emitter settings. It picks a
 *   colour between two values, a speed in a range and a direction inside a
 *   cone around the vertical axis (or straight up when the cone is nearly
 *   zero), and transforms the direction by the emitter matrix. It then picks
 *   the scale, a start angle, a spin of at least one, the hold time and the
 *   opacity limit, and computes the fade-in and fade-out rates from random
 *   ramp lengths.
 * Evidence: func_116DD8 mixes two packed colours by a factor and func_11BA10
 *   transforms a vector by a matrix. The names follow from the use of the
 *   settings as low and high limits; the unit of the spin value is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0E0078; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0E0078 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    float speed_min_00;
    float speed_max_04;
    float scale_min_08;
    float scale_max_0C;
    float spin_min_10;
    float spin_max_14;
    int hold_min_18;
    int hold_max_1C;
    int ramp_min_20;
    int ramp_max_24;
    float cone_28;
    unsigned int count_2C;
    unsigned int color_min_30;
    unsigned int color_max_34;
} Emitter;

typedef struct {
    Vec3 local_00;
    Emitter *emitter_0C;
    Mat4 *transform_10;
    int frame_14;
    int hold_18;
    float rise_1C;
    float fall_20;
    float alpha_24;
    float alpha_limit_28;
    unsigned char spin_2C;
    unsigned char tracks_source_2D;
} ParticleState;

typedef struct {
    char pad_00[6];
    unsigned char angle_06;
    char pad_07;
    unsigned int color_08;
    Vec3 source_position_0C;
    float scale_18;
    unsigned int base_color_1C;
    Vec3 transformed_20;
    float base_scale_2C;
    ParticleState fade_30;
} Particle;

extern "C" {
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern unsigned int func_116DD8(unsigned int a, unsigned int b, float t);
extern void func_11BA10(Vec3 *out, Mat4 *m, Vec3 *in);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomFloat(float low, float high)
{
    float width;

    width = high - low;
    return low + width * RandomUnit();
}

static __inline__ int RandomBelow(int count)
{
    if (count != 0) {
        return rand() % count;
    }
    return 0;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ bool IsZero(float x)
{
    return __builtin_fabsf(x) <= 0.00001f;
}

static __inline__ void RandomCircle(Vec2 *out)
{
    float angle;

    angle = RandomUnit() * 2.0f * 3.1415927410125732f;
    out->x = cosf(angle);
    out->y = sinf(angle);
}

static __inline__ void RandomInCone(Vec3 *out, float speed, float cone)
{
    Vec2 circle;
    float angle;
    float radius;

    if (IsZero(cone)) {
        out->x = 0.0f;
        out->y = speed;
        out->z = 0.0f;
    } else {
        angle = cone * RandomUnit();
        RandomCircle(&circle);
        out->y = cosf(angle) * speed;
        radius = sinf(angle) * speed;
        out->x = radius * circle.x;
        out->z = radius * circle.y;
    }
}

void func_0E0078(Particle *particle)
{
    ParticleState *state;
    Emitter *emitter;

    state = &particle->fade_30;
    emitter = state->emitter_0C;
    particle->base_color_1C = particle->color_08 = func_116DD8(emitter->color_min_30, emitter->color_max_34, RandomUnit());
    RandomInCone(&state->local_00, RandomFloat(emitter->speed_min_00, emitter->speed_max_04), emitter->cone_28);
    func_11BA10(&particle->transformed_20, state->transform_10, &state->local_00);
    particle->base_scale_2C = particle->scale_18 = RandomFloat(emitter->scale_min_08, emitter->scale_max_0C);
    particle->angle_06 = RandomBelow(256);
    state->spin_2C = (int)(RandomFloat(emitter->spin_min_10, emitter->spin_max_14) * 256.0f);
    if (state->spin_2C == 0) {
        state->spin_2C = 1;
    }
    state->hold_18 = RandomInt(emitter->hold_min_18, emitter->hold_max_1C);
    state->frame_14 = 0;
    state->alpha_limit_28 = (float)(RandomBelow(47) + 80);
    state->alpha_24 = 0.0f;
    state->rise_1C = state->alpha_limit_28 / (float)RandomInt(emitter->ramp_min_20, emitter->ramp_max_24);
    state->fall_20 = -state->alpha_limit_28 / (float)RandomInt(emitter->ramp_min_20, emitter->ramp_max_24);
}
}
