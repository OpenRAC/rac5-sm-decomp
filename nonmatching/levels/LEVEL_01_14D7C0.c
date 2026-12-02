/* USA LEVEL_01.REL:0x14D7C0.
 *
 * The source retains two ordered bursts and the optional particle.
 * Pinned link yields 1288 of 1400 bytes, with 347 differing words from
 * +0x4 and displaced sqrtf calls.
 * Reopen with the burst and vector lifetimes across the sqrtf fallbacks.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0xF8];
    void *effects;
} Actor;

typedef struct {
    Actor *actor;
    char pad04[0x18];
    unsigned int variation;
    char pad20[4];
    unsigned char alternate_counts;
} EffectState;

typedef struct EffectObject {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x1C];
    EffectState *state;
} EffectObject;

typedef struct {
    float spread;
    float scale;
    char pad08[0x1C];
    unsigned int color;
} Settings;

typedef struct {
    Vec3 position;
    float spread;
    float weight;
    Vec3 direction;
    float bias;
    Settings *settings;
} Burst;

typedef struct {
    char pad00[0x28];
    float scale_first;
    unsigned int color_first;
    float scale_second;
    unsigned int color_second;
    unsigned int particle_color;
    float speed;
    float decay;
    unsigned int use_particle;
} Variation;

typedef struct {
    Vec3 position;
    Vec3 orientation;
    float speed;
    float age;
    float lifetime;
    float fade_time;
    float alpha_rate;
    float azimuth_cos;
    float azimuth_sin;
    float elevation_sin;
    float elevation_cos;
    float decay;
    unsigned int color;
    float field44;
    float field48;
    unsigned int field4C;
} Particle;

extern int D_00207230, D_00207234;
extern Settings D_00207268, D_00207290;
extern Variation D_0021CD10[];
extern Vec3 D_00217E78;
extern float sqrtf(float value);
extern float cosf(float value);
extern int rand(void);
extern int func_024C98(void *group, void *mode, void *effects);
extern void func_0E6848(int handle, Burst *burst, int count, float x, float y);
extern void *func_097658(char *record, int index, int extra);

static __inline__ Vec3 difference(Vec3 *target, Vec3 *origin)
{
    Vec3 delta;

    delta.x = target->x - origin->x;
    delta.y = target->y - origin->y;
    delta.z = target->z - origin->z;
    return delta;
}

static __inline__ float length(Vec3 *v)
{
    return __builtin_sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void add_scaled(Vec3 *result, Vec3 *base, Vec3 *delta, float scale)
{
    result->x = base->x + delta->x * scale;
    result->y = base->y + delta->y * scale;
    result->z = base->z + delta->z * scale;
}

void func_14D7C0(EffectObject *object, EffectObject *target)
{
    EffectState *state = object->state;
    Vec3 delta = difference(&target->position, &object->position);
    Burst burst;
    float scale, angle, sine, cosine;
    Variation *variation;
    Particle *particle;
    int count;
    int allocated;

    scale = 0.1f / length(&delta);
    add_scaled(&burst.position, &object->position, &delta, scale);
    delta.y += 0.5f;
    scale = 1.0f / length(&delta);
    burst.direction.x = scale * delta.x;
    burst.direction.y = scale * delta.y;
    burst.direction.z = scale * delta.z;
    burst.spread = 0.2f;
    burst.weight = 1.0f;
    burst.bias = 0.0f;
    D_00207268.scale = D_0021CD10[state->variation].scale_first;
    D_00207268.color = D_0021CD10[state->variation].color_first;
    burst.settings = &D_00207268;
    count = 0x48;
    if (state->alternate_counts != 0)
        count = func_024C98((void *)2, (void *)1, object->state->actor->effects) ? 12 : 20;
    func_0E6848(D_00207230, &burst, count, 0.0f, 0.0f);

    burst.spread = 0.1f;
    burst.weight = 0.4f;
    burst.bias = 0.0f;
    D_00207290.scale = D_0021CD10[state->variation].scale_second;
    D_00207290.color = D_0021CD10[state->variation].color_second;
    burst.settings = &D_00207290;
    count = 0x48;
    if (state->alternate_counts != 0)
        count = func_024C98((void *)2, (void *)1, object->state->actor->effects) ? 5 : 7;
    func_0E6848(D_00207230, &burst, count, 0.0f, 0.0f);

    variation = &D_0021CD10[state->variation];
    if (variation->use_particle == 0)
        return;
    particle = func_097658((char *)&allocated, D_00207234, 1);
    if (particle == 0)
        return;

    add_scaled(&particle->position, &object->position, &delta, 0.25f);
    variation = &D_0021CD10[state->variation];
    particle->orientation = D_00217E78;
    particle->speed = variation->speed * 1.33f;
    particle->lifetime = 5.00009966f;
    particle->fade_time = 2.50004983f;
    particle->decay = variation->decay * 1.33f;
    particle->age = 0.0f;
    particle->color = variation->particle_color;
    particle->field44 = 0.0f;
    particle->field48 = 0.0f;
    particle->field4C = 0;
    particle->alpha_rate = (float)(variation->particle_color >> 24) / particle->fade_time;
    angle = ((float)rand() * 4.656612873077393e-10f) * 6.28318548f - 3.14159274f;
    cosine = cosf(angle);
    sine = __builtin_sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    particle->azimuth_cos = cosine;
    particle->azimuth_sin = sine;
    cosine = cosf(0.100000009f);
    sine = __builtin_sqrtf(1.0f - cosine * cosine);
    particle->elevation_cos = cosine;
    particle->elevation_sin = sine;
}
