/* RAC5 role
 * Symbol: func_111B38
 * Name: SpawnBeamParticle
 * Kind: descriptive
 * Subsystem: Effects / Beam particles
 * Confidence: medium
 * Behavior: Takes one record from a particle pool and does nothing when none
 *   is free. It samples a point and a direction from the spawn description at
 *   the fraction index over count, picks a random scale in the given range,
 *   and builds the particle's basis from the direction. It copies the
 *   request's settings, optionally sets a flag to 2, calls the init callback
 *   of every registered state, computes the particle's local and world
 *   matrices, creates its model with them, and enters the initial state chosen
 *   by the settings.
 * Evidence: func_080558 allocates from the pool, func_0FFB58 samples the
 *   emitter description, func_0EC3A0 and func_0ECD00 combine and scale
 *   matrices, and func_13EB00 fills the model from the library at D_0015CF90.
 *   The names of the state callbacks and several fields are not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x111B38, LEVEL_21.REL + 0x111B38; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x111B38 */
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
    SampleDesc *sample;
    float minimum_scale;
    float maximum_scale;
} SpawnRange;

typedef struct {
    int initial_state;
    float f04;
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
    int a, b, c;
} Counters;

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

struct Particle {
    char pad00[4];
    int state;
    char pad08[0x74];
    Transform basis;
    float rotation[12];
    float transform[12];
    unsigned char flag;
    unsigned char reset;
    unsigned short type;
    char child[0x110];
    Vec3 sample_position;
    Vec3 position;
    char pad238[0xC];
    float scale;
    float f248;
    float f24C;
    int f250;
    ParticleConfig *config;
    void (*const *callbacks)(void);
    char model[0x68];
    Counters counters;
    int f2D0;
};

extern Pool D_002F0A68;
extern int D_00170330[];
extern void (*const D_00170338[])(void);
extern CallbackTable D_00170328;
extern char D_0015CF90[];
extern float D_00170318[];

extern Particle *func_080558(int *allocated, Pool *pool, int count);
extern void func_0FFB58(Vec3 *point, Vec3 *direction, SampleDesc *sample, float t);
extern int rand(void);
extern void func_0EBEC0(Vec3 *side, Vec3 *up, Vec3 *forward);
extern void func_0E98E8(float *matrix);
extern void func_0FCF28(char *object);
extern void func_0FCF38(float *matrix, char *object);
extern void func_0EC3A0(Transform *out, float *a, Transform *b);
extern void func_0ECD00(float *out, void *a1, Transform *matrix, float x, float y, float z);
extern void func_13EB00(char *model, char *library, float *matrix, float *color, Vec3 *forward);

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float RandRange(float lo, float hi)
{
    float span;

    span = hi - lo;
    return lo + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void SetType(Particle *particle, unsigned short type)
{
    particle->f250 = 0;
    particle->type = type;
}

static __inline__ void ClearCounters(Counters *counters)
{
    counters->c = 0;
    counters->a = 0;
    counters->b = 0;
}

static __inline__ void UpdateTransform(Particle *particle, Transform *world)
{
    func_0EC3A0(world, particle->rotation, &particle->basis);
    func_0ECD00(particle->transform, 0, world, particle->scale, particle->scale, particle->scale);
}

static __inline__ void EnterState(Particle *particle, int state)
{
    StateCallbacks *callbacks;

    particle->state = state;
    callbacks = D_00170328.table + state;
    if (callbacks->enter != 0) {
        callbacks->enter(particle);
    }
}

void func_111B38(SpawnArgs *args)
{
    Vec3 position;
    Vec3 direction;
    Transform transform;
    int allocated;
    float f28;
    float t;
    float scale;
    Particle *particle;
    ParticleConfig *config;
    SpawnRange *range;
    int *initial_state;
    StateCallbacks *state;
    StateCallbacks *end;

    f28 = args->f28;
    particle = func_080558(&allocated, &D_002F0A68, 1);
    if (allocated == 0) {
        return;
    }
    config = args->config;
    initial_state = &D_00170330[config->initial_state];
    range = args->range;
    t = (float)args->sample_index / (float)args->sample_count;
    func_0FFB58(&position, &direction, range->sample, t);
    scale = RandRange(range->minimum_scale, range->maximum_scale);
    particle->f248 = f28;
    func_0EBEC0(&particle->basis.axis[0], &particle->basis.axis[1], &direction);
    Copy3(&particle->basis.axis[2], &direction);
    particle->scale = scale;
    Copy3(&particle->basis.position, &position);
    particle->sample_position = position;
    particle->position = args->position;
    particle->callbacks = D_00170338;
    particle->config = config;
    particle->f24C = config->f04;
    func_0E98E8(particle->rotation);
    particle->f250 = 0;
    particle->flag = 0;
    particle->reset = 0;
    SetType(particle, args->type);
    if (args->flags & 1) {
        particle->flag = 2;
    }
    state = D_00170328.table;
    end = state + D_00170328.count;
    for (; state != end; state++) {
        if (state->init != 0) {
            state->init(particle);
        }
    }
    func_0FCF28(particle->child);
    func_0FCF38(particle->rotation, particle->child);
    UpdateTransform(particle, &transform);
    ClearCounters(&particle->counters);
    func_13EB00(particle->model, D_0015CF90, particle->transform, D_00170318, &transform.axis[2]);
    particle->f2D0 = 0;
    EnterState(particle, *initial_state);
}
