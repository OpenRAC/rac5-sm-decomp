/* USA LEVEL_15.REL and LEVEL_21.REL at 0x101BC8.
 * Linked with gnu-ee-trial-divpad, 844 of 852 bytes.
 * 176 differing words by offset, first difference at +0x5C.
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
    float basis[12];
    float rotation[12];
    float transform[12];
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
    int counts[3];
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
extern void func_0EBEC0(float *, float *, float *);
extern void func_0E98E8(float *);
extern void func_0FCF28(void *);
extern void func_0FCF38(float *, const void *);
extern void func_0FD858(char *, int);
extern void func_0FDA00(Preset *, int);
extern void func_0EC3A0(Transform *, float *, float *);
extern void func_0ECD00(float *, void *, const Transform *, float, float, float);
extern void func_13EB00(char *, char *, float *, float *, Vec3 *);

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
    StateCallbacks *state;
    StateCallbacks *end;
    float min_scale;
    float span;
    float scale;
    unsigned int i;

    particle = func_080558(&allocated, &D_002ED088, 1);
    if (!allocated)
        return;

    config = args->config;
    initial_state = &D_0016FB08[config->initial_state];
    range = args->range;
    func_0FFB58(&position, &direction, range->sample,
                (float)args->sample_index / (float)args->sample_count);
    min_scale = range->minimum_scale;
    span = range->maximum_scale - min_scale;
    scale = min_scale + span * ((float)rand() * 4.656612873077393e-10f);
    particle->f22C = f28;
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
    particle->callbacks = D_0016FB10;
    particle->config = config;
    particle->f234 = 1.0f;
    particle->f230 = config->f04;
    func_0E98E8(particle->rotation);
    particle->reset_value = 0;
    particle->flag = 0;
    particle->reset = 0;
    particle->type = args->type;
    if (args->flags & 1)
        particle->flag = 2;

    state = D_0016FB00.table;
    end = state + D_0016FB00.count;
    for (; state != end; ++state)
        if (state->init)
            state->init(particle);

    func_0FCF28(particle->child);
    func_0FCF38(particle->rotation, particle->child);
    func_0FD858(particle->preset_a, (int)config->preset);
    func_0FDA00(&particle->preset_b, (int)D_0015BE88);
    func_0EC3A0(&transform, particle->rotation, particle->basis);
    scale = particle->scale;
    func_0ECD00(particle->transform, 0, &transform, scale, scale, scale);
    particle->counts[2] = 0;
    particle->counts[0] = 0;
    particle->counts[1] = 0;
    for (i = 0; i < 5; ++i)
        func_13EB00(particle->models[i].data, D_0015C380[i], particle->transform,
                    D_0016FAC0[i], &transform.axis[2]);
    particle->last_count = 0;
    particle->state = *initial_state;
    state = &D_0016FB00.table[particle->state];
    if (state->enter)
        state->enter(particle);
}
