/* RAC5 role
 * Symbol: func_106A90
 * Name: SpawnThrownPart
 * Kind: descriptive
 * Subsystem: Giant Clank / Particles
 * Confidence: medium
 * Behavior: Creates one thrown part from a spawn record. It takes the start
 *   point from the sample source, turns the part along the line to the
 *   requested position, picks a random size in the range, resets its trails,
 *   slots and emitters, builds the world transforms and three models, plays
 *   the start sound when the listener is near and calls the first state of its
 *   class.
 * Evidence: The object comes from the pool D_002ED948, its class callbacks
 *   are in D_0016FD68, func_12B2C0 plays sound 13 at the part position, and
 *   LEVEL_15_107348 moves the same record along its path. What the part looks
 *   like in the game is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x106A90, LEVEL_21.REL + 0x106A90; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x106A90 */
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
    unsigned char active;
    char pad01[0x2F];
} Trail;

typedef struct {
    float weight;
    int count;
} Slot;

typedef struct {
    char data[0x14];
} Emitter;

typedef struct Voice Voice;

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
    Transform scaled;
    char child[0x110];
    Vec3 sample_position;
    Vec3 position;
    char pad254[0xC];
    float scale;
    float f264;
    float f268;
    float f26C;
    float f270;
    float f274;
    Trail trails[8];
    Slot slots[2];
    Emitter emitters[2];
    ParticleConfig *config;
    const void *callbacks;
    Animation *animation;
    Model models[3];
    Counts counts;
    int parameter;
    Voice *voice;
    char pad588[8];
    int voice_state;
};

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Listener;

typedef struct {
    char pad00[0x10];
    float range;
} SoundGroup;

typedef struct {
    char pad00[8];
    float pitch;
    float inner;
    float outer;
    char pad14[0x14];
    float volume;
} SoundInfo;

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

extern ParticleSystem D_002ED948;
extern SceneBasis D_002F3D68;
extern CallbackTable D_0016FD68[];
extern const unsigned char D_0016FD70[];
extern FactorHolder D_002EE420;
extern Vec3 D_0016FC58;
extern char *D_0015C6E0[3];
extern float D_0016FC98[3][3];
extern Listener D_00177D78;
extern SoundGroup D_002F2FE0[];
extern SoundInfo D_0015D5C8[];

extern Particle *func_080558(int *, Pool *, int);
extern void func_0FFB58(Vec3 *, Vec3 *, SampleDesc *, float);
extern float sqrtf(float);
extern int rand(void);
extern void func_13B688(Animation **);
extern void func_0EBEC0(Vec3 *, Vec3 *, Vec3 *);
extern void func_0E98E8(Transform *);
extern void func_104AE8(Particle *);
extern void func_104BF0(Emitter *);
extern void func_12B488(Voice **, int);
extern Voice *func_12B2C0(int, SoundGroup *, Vec3 *, Voice **, float, float, float, float);
extern int func_13BAF0(void *, void *, FactorHolder *, float, float);
extern void func_0FCF28(void *);
extern void func_0FCF38(Transform *, const void *);
extern void func_0EC3A0(Transform *, Transform *, Transform *);
extern void func_0ECD00(Transform *, void *, const Transform *, float, float, float);
extern void func_0EC9F8(Transform *, void *, const Transform *, float, float, float);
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

static __inline__ void ClearTrails(Trail *trails)
{
    int i;

    for (i = 0; i < 8; i++)
        trails[i].active = 0;
}

static __inline__ void ResetSlots(Particle *particle)
{
    int i;

    for (i = 0; i < 2; i++) {
        particle->slots[i].weight = 1.0f;
        particle->slots[i].count = 0;
    }
}

static __inline__ void ResetEmitters(Particle *particle)
{
    unsigned int i;

    for (i = 0; i < 2; ++i)
        func_104BF0(&particle->emitters[i]);
}

static __inline__ void ResetFlags(Particle *particle)
{
    particle->flag08 = 0;
    particle->flag0A = 0;
    particle->flag09 = 0;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void PlayNear(int index, Vec3 *position, Voice **voice)
{
    Listener *listener;
    SoundGroup *group;
    SoundInfo *info;

    if (voice != 0 && *voice != 0)
        func_12B488(voice, index);
    listener = &D_00177D78;
    group = &D_002F2FE0[index];
    if (DistanceSquared(&listener->position, position) > group->range)
        return;
    info = &D_0015D5C8[index];
    func_12B2C0(index, group, position, voice, info->inner, info->outer, info->volume, info->pitch);
}

static __inline__ void SetState(Particle *particle, int state)
{
    StateCallbacks *entry;

    particle->state = state;
    entry = &D_0016FD68[particle->config->class_index].table[state];
    if (entry->enter)
        entry->enter(particle);
}

static __inline__ void InitStates(Particle *particle)
{
    CallbackTable *table = &D_0016FD68[particle->config->class_index];
    StateCallbacks *state = table->table;
    StateCallbacks *end = state + table->count;

    for (; state != end; ++state)
        if (state->init)
            state->init(particle);
}

void func_106A90(SpawnArgs *args)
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
    float phase;
    unsigned int i;

    particle = func_080558(&allocated, &D_002ED948.pool, 1);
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
    particle->f268 = f28;
    particle->f264 = 0.0f;
    SetDirection(&particle->basis, &axis);
    particle->scale = scale;
    Copy3(&particle->basis.position, &position);
    particle->sample_position = sample;
    particle->position = position;
    particle->callbacks = D_0016FD70;
    particle->config = config;
    particle->f26C = config->f04;
    particle->f270 = 1.0f;
    func_0E98E8(&particle->rotation);
    particle->f274 = 0.0f;
    particle->parameter = args->parameter;
    ResetFlags(particle);
    ClearTrails(particle->trails);
    func_104AE8(particle);
    ResetSlots(particle);
    func_13BAF0(D_002ED948.animations, &particle->animation, &D_002EE420, 0.0f, 1.0f);

    func_0FCF28(particle->child);
    func_0FCF38(&particle->rotation, particle->child);
    Multiply(&transform, &particle->rotation, &particle->basis);
    Scale(&particle->transform, &transform, particle->scale);
    Translate(&particle->translated, &particle->transform, &D_0016FC58);
    Scale(&particle->scaled, &particle->translated, D_002ED948.model_scale);
    ResetEmitters(particle);
    ClearCounts(&particle->counts);
    for (i = 0; i < 3; ++i)
        func_13EB00(particle->models[i].data, D_0015C6E0[i], &particle->transform, D_0016FC98[i], &transform.axis[2]);
    particle->voice = 0;
    PlayNear(13, &particle->transform.position, &particle->voice);
    particle->voice_state = 0;
    InitStates(particle);
    SetState(particle, 0);
}
