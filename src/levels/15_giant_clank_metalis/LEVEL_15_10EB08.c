/* RAC5 role
 * Symbol: func_10EB08
 * Name: SpawnTargetFacingParticle
 * Kind: descriptive
 * Subsystem: Particles / Spawning
 * Confidence: high
 * Behavior: Takes one element from a particle stream; when one is granted it
 *   samples a start point from the spawn record, aims the basis of the
 *   particle along the unit vector from that point to the requested position,
 *   picks a random scale between two limits, fills the rotation, scaled and
 *   translated transforms, resets the animation and two models, runs the init
 *   callbacks of its class and enters state 0. Returns nothing.
 * Evidence: func_080558 grants the element and reports the count tested
 *   first, func_0FFB58 fills the sample from index over count, a fallback axis
 *   of D_002F3D68 replaces a vector of nearly zero length, and D_00170198 is
 *   the per-class state table whose callbacks receive the particle. The
 *   original names of the particle and of its configuration fields are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10EB08, LEVEL_21.REL + 0x10EB08; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10EB08 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct SampleDesc SampleDesc;
typedef struct { char data[0x60]; } Pool;
typedef struct Particle Particle;

typedef struct {
    float a, b, c;
} Counts;

typedef struct Animation Animation;
typedef struct FactorHolder FactorHolder;

typedef struct {
    SampleDesc *sample;
    float minimum_scale;
    float maximum_scale;
} SpawnRange;

typedef struct {
    int class_index;
    float f04;
    char pad08[0x10C];
    char preset[1];
} ParticleConfig;

typedef struct {
    char pad00[4];
    unsigned int flags;
    int parameter;
    int sample_index;
    int sample_count;
    char pad14[4];
    Vec3 position;
    char pad24[4];
    float f28;
    SpawnRange *range;
    ParticleConfig *config;
} SpawnArgs;

typedef struct {
    void (*init)(Particle *);
    char pad04[4];
    void (*enter)(Particle *);
    char pad0C[0x10];
} StateCallbacks;

typedef struct {
    StateCallbacks *table;
    int count;
} CallbackTable;

typedef struct {
    char data[0x68];
} Model;

typedef struct {
    float f[2];
    int w;
} PresetRecord;

typedef struct {
    int flag;
    PresetRecord records[2];
} Preset;

struct Particle {
    char pad00[4];
    int state;
    unsigned char flag08;
    unsigned char flag09;
    unsigned char flag0A;
    char pad0B[0x31];
    Transform basis;
    Transform rotation;
    Transform transform;
    Transform translated;
    char child[0x110];
    Vec3 sample_position;
    Vec3 position;
    char pad224[0xC];
    float scale;
    float f234;
    float f238;
    float f23C;
    float f240;
    char pad244[0x90];
    ParticleConfig *config;
    const void *callbacks;
    Animation *animation;
    Model models[2];
    Counts counts;
    int parameter;
    char preset_a[0x24];
    Preset preset_b;
    int last_count;
};

typedef struct {
    char pad00[0x18];
    Vec3 fallback_axis;
} SceneBasis;

typedef struct {
    Pool pool;
    float model_scale;
    char pad64[0x8C];
    char animations[4];
} ParticleSystem;

extern ParticleSystem D_002EFDE8;
extern SceneBasis D_002F3D68;
extern CallbackTable D_00170198[];
extern const unsigned char D_001701A0[];
extern FactorHolder D_002F0340;
extern char D_0015CB10[];
extern Vec3 D_001700A8;
extern char D_0015CB28[];
extern float D_001700C8[2][3];

extern Particle *func_080558(int *, Pool *, int);
extern void func_0FFB58(Vec3 *, Vec3 *, SampleDesc *, float);
extern float sqrtf(float);
extern int rand(void);
extern void func_13B688(Animation **);
extern void func_0EBEC0(Vec3 *, Vec3 *, Vec3 *);
extern void func_0E98E8(Transform *);
extern void func_10D4C0(Particle *);
extern int func_13BAF0(void *, void *, FactorHolder *, float, float);
extern void func_0FCF28(void *);
extern void func_0FCF38(Transform *, const void *);
extern void func_0FD858(char *, int);
extern void func_0FDA00(Preset *, int);
extern void func_0EC3A0(Transform *, Transform *, Transform *);
extern void func_0ECD00(Transform *, void *, const Transform *, float, float, float);
extern void func_0EC9F8(Transform *, void *, const Transform *, float, float, float);
extern void func_0ECE10(int, Transform *, float, float, float);
extern void func_13EB00(char *, char *, Transform *, float *, Vec3 *);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void SetDirection(Transform *t, Vec3 *direction)
{
    func_0EBEC0(&t->axis[0], &t->axis[1], direction);
    Copy3(&t->axis[2], direction);
}

static __inline__ float RandomBetween(float low, float high)
{
    float span = high - low;

    return low + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void Multiply(Transform *out, Transform *a, Transform *b)
{
    func_0EC3A0(out, a, b);
}

static __inline__ void Scale(Transform *out, const Transform *in, float scale)
{
    func_0ECD00(out, 0, in, scale, scale, scale);
}

static __inline__ void ClearCounts(Counts *counts)
{
    counts->c = 0;
    counts->a = 0;
    counts->b = 0;
}

static __inline__ void ScaleInPlace(Transform *t, float scale)
{
    func_0ECE10(0, t, scale, scale, scale);
}

static __inline__ void Translate(Transform *out, const Transform *in, const Vec3 *offset)
{
    func_0EC9F8(out, 0, in, offset->x, offset->y, offset->z);
}

static __inline__ void NormalizeOr(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared < 2.384185791015625e-7f) {
        Copy3(out, fallback);
    } else {
        float length = Sqrt(squared);
        float inverse = 1.0f / length;

        out->x = inverse * v->x;
        out->y = inverse * v->y;
        out->z = inverse * v->z;
    }
}

static __inline__ void ResetFlags(Particle *particle)
{
    particle->flag08 = 0;
    particle->flag0A = 0;
    particle->flag09 = 0;
}

static __inline__ void SetState(Particle *particle, int state)
{
    StateCallbacks *entry;

    particle->state = state;
    entry = &D_00170198[particle->config->class_index].table[state];
    if (entry->enter)
        entry->enter(particle);
}

static __inline__ void InitStates(Particle *particle)
{
    CallbackTable *table = &D_00170198[particle->config->class_index];
    StateCallbacks *state = table->table;
    StateCallbacks *end = state + table->count;

    for (; state != end; ++state)
        if (state->init)
            state->init(particle);
}

void func_10EB08(SpawnArgs *args)
{
    Vec3 sample;
    Vec3 sample_direction;
    Vec3 position;
    Vec3 direction;
    Vec3 axis;
    Transform transform;
    int allocated;
    float f28 = args->f28;
    SpawnRange *range = args->range;
    ParticleConfig *config = args->config;
    const SceneBasis *scene = &D_002F3D68;
    Particle *particle;
    float scale;
    float model_scale;
    float phase;
    unsigned int i;

    particle = func_080558(&allocated, &D_002EFDE8.pool, 1);
    if (!allocated)
        return;

    phase = (float)args->sample_index / (float)args->sample_count;
    func_0FFB58(&sample, &sample_direction, range->sample, phase);
    Copy3(&position, &args->position);
    Subtract(&direction, &position, &sample);
    NormalizeOr(&axis, &direction, &scene->fallback_axis);
    scale = range->minimum_scale;
    scale = RandomBetween(scale, range->maximum_scale);
    func_13B688(&particle->animation);
    particle->f234 = f28;
    SetDirection(&particle->basis, &axis);
    particle->scale = scale;
    Copy3(&particle->basis.position, &position);
    particle->sample_position = sample;
    particle->position = position;
    particle->callbacks = D_001701A0;
    particle->config = config;
    particle->f238 = config->f04;
    particle->f240 = 1.0f;
    func_0E98E8(&particle->rotation);
    particle->f23C = 0.0f;
    particle->parameter = args->parameter;
    ResetFlags(particle);
    func_10D4C0(particle);
    func_13BAF0(D_002EFDE8.animations, &particle->animation, &D_002F0340, 0.0f, 1.0f);

    func_0FCF28(particle->child);
    func_0FCF38(&particle->rotation, particle->child);
    func_0FD858(particle->preset_a, (int)config->preset);
    func_0FDA00(&particle->preset_b, (int)D_0015CB10);
    Multiply(&transform, &particle->rotation, &particle->basis);
    Scale(&particle->transform, &transform, particle->scale);
    model_scale = D_002EFDE8.model_scale;
    Translate(&particle->translated, &particle->transform, &D_001700A8);
    ScaleInPlace(&particle->translated, model_scale);
    ClearCounts(&particle->counts);
    for (i = 0; i < 2; ++i)
        func_13EB00(particle->models[i].data, D_0015CB28, &particle->transform, D_001700C8[i], &transform.axis[2]);
    particle->last_count = 0;
    InitStates(particle);
    SetState(particle, 0);
}
