/* RAC5 role
 * Symbol: func_101BC8
 * Name: SpawnSampledParticle
 * Kind: descriptive
 * Subsystem: Particles / Spawning
 * Confidence: high
 * Behavior: Takes one element from the particle stream; when one is granted
 *   it samples a start point and a direction from the spawn record, picks a
 *   random scale between two limits, fills the basis, rotation and scaled
 *   transform of the particle, resets its animation records and five models,
 *   runs the registered init callbacks and enters the initial state chosen by
 *   the configuration. Returns nothing.
 * Evidence: func_080558 grants the element and reports the count tested
 *   first, func_0FFB58 fills the point and direction from sample index over
 *   sample count, rand gives the scale, and D_0016FB00 is the state table
 *   whose callbacks receive the particle. The original names of the particle
 *   class and of the configuration fields are unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x101BC8, LEVEL_21.REL + 0x101BC8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x101BC8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct SampleDesc SampleDesc;
typedef struct Pool Pool;
typedef struct Particle Particle;

typedef struct {
    int a, b, c;
} Counts;

typedef struct {
    SampleDesc *sample;
    float minimum_scale;
    float maximum_scale;
} SpawnRange;

typedef struct {
    int initial_state;
    float f04;
    char pad08[0x114];
    char preset[1];
} ParticleConfig;

typedef struct {
    char pad00[4];
    unsigned int flags;
    unsigned short type;
    char pad0A[2];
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
    char pad08[0x58];
    Transform basis;
    Transform rotation;
    Transform transform;
    unsigned char flag;
    unsigned char reset;
    unsigned short type;
    char child[0x110];
    Vec3 sample_position;
    Vec3 position;
    char pad21C[0xC];
    float scale;
    float f22C;
    float f230;
    float f234;
    int reset_value;
    ParticleConfig *config;
    const void *callbacks;
    Model models[5];
    Counts counts;
    char preset_a[0x24];
    Preset preset_b;
    int last_count;
};

extern Pool D_002ED088;
extern int D_0016FB08[];
extern const unsigned char D_0016FB10[];
extern CallbackTable D_0016FB00;
extern char D_0015BE88[];
extern char *D_0015C380[5];
extern float D_0016FAC0[5][3];

extern Particle *func_080558(int *, Pool *, int);
extern void func_0FFB58(Vec3 *, Vec3 *, SampleDesc *, float);
extern int rand(void);
extern void func_0EBEC0(Vec3 *, Vec3 *, Vec3 *);
extern void func_0E98E8(Transform *);
extern void func_0FCF28(void *);
extern void func_0FCF38(Transform *, const void *);
extern void func_0FD858(char *, int);
extern void func_0FDA00(Preset *, int);
extern void func_0EC3A0(Transform *, Transform *, Transform *);
extern void func_0ECD00(Transform *, void *, const Transform *, float, float, float);
extern void func_13EB00(char *, char *, Transform *, float *, Vec3 *);

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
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

static __inline__ void ResetFlags(Particle *particle)
{
    particle->reset_value = 0;
    particle->flag = 0;
    particle->reset = 0;
}

static __inline__ void SetState(Particle *particle, int state)
{
    StateCallbacks *entry;

    particle->state = state;
    entry = &D_0016FB00.table[state];
    if (entry->enter)
        entry->enter(particle);
}

static __inline__ void InitStates(Particle *particle)
{
    StateCallbacks *state = D_0016FB00.table;
    StateCallbacks *end = state + D_0016FB00.count;

    for (; state != end; ++state)
        if (state->init)
            state->init(particle);
}

void func_101BC8(SpawnArgs *args)
{
    Vec3 position;
    Vec3 direction;
    Transform transform;
    int allocated;
    float f28 = args->f28;
    Particle *particle;
    ParticleConfig *config;
    SpawnRange *range;
    int *initial_state;
    float scale;
    unsigned int i;

    particle = func_080558(&allocated, &D_002ED088, 1);
    if (!allocated)
        return;

    config = args->config;
    initial_state = &D_0016FB08[config->initial_state];
    range = args->range;
    func_0FFB58(&position, &direction, range->sample, (float)args->sample_index / (float)args->sample_count);
    scale = range->minimum_scale;
    scale = RandomBetween(scale, range->maximum_scale);
    particle->f22C = f28;
    SetDirection(&particle->basis, &direction);
    particle->scale = scale;
    Copy3(&particle->basis.position, &position);
    particle->sample_position = position;
    particle->position = args->position;
    particle->callbacks = D_0016FB10;
    particle->config = config;
    particle->f230 = config->f04;
    particle->f234 = 1.0f;
    func_0E98E8(&particle->rotation);
    ResetFlags(particle);
    particle->type = args->type;
    particle->reset_value = 0;
    if (args->flags & 1)
        particle->flag = 2;
    InitStates(particle);

    func_0FCF28(particle->child);
    func_0FCF38(&particle->rotation, particle->child);
    func_0FD858(particle->preset_a, (int)config->preset);
    func_0FDA00(&particle->preset_b, (int)D_0015BE88);
    Multiply(&transform, &particle->rotation, &particle->basis);
    Scale(&particle->transform, &transform, particle->scale);
    ClearCounts(&particle->counts);
    for (i = 0; i < 5; ++i)
        func_13EB00(particle->models[i].data, D_0015C380[i], &particle->transform, D_0016FAC0[i], &transform.axis[2]);
    particle->last_count = 0;
    SetState(particle, *initial_state);
}
