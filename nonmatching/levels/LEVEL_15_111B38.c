/* USA LEVEL_15.REL and LEVEL_21.REL at 0x111B38.
 * Linked with gnu-ee-trial-divpad, 744 of 748 bytes.
 * 152 differing words by offset, first difference at +0x5C.
 * Review the remaining frame and call lifetimes. The pinned and divpad routes
 * bracket the required divide delay.
 */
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
    float basis[12];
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
    int counts[4];
};

extern Pool D_002F0A68;
extern int D_00170330[];
extern void (*const D_00170338[])(void);
extern CallbackTable D_00170328;
extern char D_0015CF90[];
extern float D_00170318[];

extern Particle *func_080558(int *, Pool *, int);
extern void func_0FFB58(Vec3 *, Vec3 *, SampleDesc *, float);
extern int rand(void);
extern void func_0EBEC0(float *, float *, float *);
extern void func_0E98E8(float *);
extern void func_0FCF28(void *);
extern void func_0FCF38(float *, const void *);
extern void func_0EC3A0(Transform *, float *, float *);
extern void func_0ECD00(float *, void *, const Transform *, float, float, float);
extern void func_13EB00(char *, char *, float *, float *, Vec3 *);

void func_111B38(SpawnArgs *args)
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
    StateCallbacks *state;
    StateCallbacks *end;
    float min_scale;
    float span;
    float scale;

    particle = func_080558(&allocated, &D_002F0A68, 1);
    if (!allocated)
        return;

    config = args->config;
    initial_state = &D_00170330[config->initial_state];
    range = args->range;
    func_0FFB58(&position, &direction, range->sample,
                (float)args->sample_index / (float)args->sample_count);
    min_scale = range->minimum_scale;
    span = range->maximum_scale - min_scale;
    scale = min_scale + span * ((float)rand() * 4.656612873077393e-10f);
    particle->f248 = f28;
    func_0EBEC0(particle->basis, particle->basis + 3, &direction.x);
    particle->basis[6] = direction.x;
    particle->basis[7] = direction.y;
    particle->basis[8] = direction.z;
    particle->scale = scale;
    particle->basis[9] = position.x;
    particle->basis[10] = position.y;
    particle->basis[11] = position.z;
    particle->sample_position = position;
    particle->position = args->position;
    particle->callbacks = D_00170338;
    particle->config = config;
    particle->f24C = config->f04;
    func_0E98E8(particle->rotation);
    particle->f250 = 0;
    particle->flag = 0;
    particle->reset = 0;
    particle->type = args->type;
    if (args->flags & 1)
        particle->flag = 2;

    state = D_00170328.table;
    end = state + D_00170328.count;
    for (; state != end; ++state)
        if (state->init)
            state->init(particle);

    func_0FCF28(particle->child);
    func_0FCF38(particle->rotation, particle->child);
    func_0EC3A0(&transform, particle->rotation, particle->basis);
    scale = particle->scale;
    func_0ECD00(particle->transform, 0, &transform, scale, scale, scale);
    particle->counts[2] = 0;
    particle->counts[0] = 0;
    particle->counts[1] = 0;
    func_13EB00(particle->model, D_0015CF90, particle->transform, D_00170318,
                &transform.axis[2]);
    particle->counts[3] = 0;
    particle->state = *initial_state;
    state = &D_00170328.table[particle->state];
    if (state->enter)
        state->enter(particle);
}
