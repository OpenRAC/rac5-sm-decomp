/* USA LEVEL_15.REL and LEVEL_21.REL at 0x10ADB8.
 * Linked with pinned, 1056 of 1108 bytes.
 * 274 differing words by offset, first difference at +0x4.
 * Review the original saved-register lifetimes for the source rotation and
 * pool tables before testing the divide interlock.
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
typedef struct EffectTable EffectTable;
typedef struct AnimationTable AnimationTable;

typedef struct {
    SampleDesc *sample;
    float minimum_scale;
    float maximum_scale;
} SpawnRange;

typedef struct {
    int initial_state;
    float f04;
    float f08;
    char pad0C[0x58];
    Vec3 offset;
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
    char pad08[0x3C];
    Vec3 offset;
    char pad50[4];
    Transform rotation;
    Transform transform;
    float orientation[4];
    Vec3 position;
    unsigned char flag;
    unsigned char reset;
    unsigned short type;
    char child[0x110];
    Vec3 sample_position;
    char pad1F0[0xC];
    Vec3 origin;
    char pad208[0x10];
    float scale;
    float f21C;
    float f220;
    float f224;
    float f228;
    int f22C;
    ParticleConfig *config;
    const void *callbacks;
    char model[0x68];
    int counts[3];
    char effect[0x8C];
    char animation[0xAC];
    void *sound;
};

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Listener;

typedef struct {
    char pad00[8];
    float fade, volume, pitch;
    char pad14[0x14];
    float distance;
} SoundParams;

typedef struct SoundObject SoundObject;
typedef struct Voice Voice;

extern Pool D_002EF910;
extern int D_0016FF58[];
extern const unsigned char D_0016FF60[];
extern CallbackTable D_0016FF50;
extern float D_002F3D68[];
extern char D_0015C808[];
extern float D_0016FF10[];
extern EffectTable *D_002EFA00;
extern AnimationTable *D_002EFA20;
extern Listener D_00177D78;
extern char D_002F2FE0[];
extern SoundParams D_0015D5C8[];

extern Particle *func_080558(int *, Pool *, int);
extern void func_0FFB58(Vec3 *, Vec3 *, SampleDesc *, float);
extern int rand(void);
extern void func_0EBEC0(Vec3 *, Vec3 *, Vec3 *);
extern void func_0E8A98(void *, void *);
extern void func_0EA938(Vec3 *, float *, Vec3 *);
extern void func_0E98E8(Transform *);
extern void func_0FCF28(void *);
extern void func_0FCF38(Transform *, const void *);
extern void func_0E8948(Transform *, float *);
extern void func_0EC3A0(Transform *, Transform *, Transform *);
extern void func_0ECD00(Transform *, void *, const Transform *, float, float, float);
extern void func_13EB00(char *, char *, Transform *, float *, Vec3 *);
extern void func_12A020(void *, EffectTable **, void *);
extern void func_11DDA0(void *, AnimationTable **);
extern Voice *func_12B2C0(int, SoundObject *, void *, void **, float, float, float, float);

void func_10ADB8(SpawnArgs *args)
{
    Vec3 position;
    Vec3 direction;
    Vec3 basis[3];
    Transform transform;
    Transform source;
    int allocated;
    float f28 = args->f28;
    Particle *particle;
    ParticleConfig *config;
    SpawnRange *range;
    int *initial_state;
    StateCallbacks *state;
    StateCallbacks *end;
    float min_scale, span, scale;
    float x, y, z;
    SoundObject *sound;
    SoundParams *params;

    particle = func_080558(&allocated, &D_002EF910, 1);
    if (!allocated)
        return;

    config = args->config;
    initial_state = &D_0016FF58[config->initial_state];
    range = args->range;
    func_0FFB58(&position, &direction, range->sample,
                (float)args->sample_index / (float)args->sample_count);
    min_scale = range->minimum_scale;
    span = range->maximum_scale - min_scale;
    scale = min_scale + span * ((float)rand() * 4.656612873077393e-10f);
    particle->f21C = f28;
    particle->scale = scale;
    particle->position = position;
    func_0EBEC0(&basis[0], &basis[1], &direction);
    basis[2] = direction;
    func_0E8A98(particle->orientation, basis);
    func_0EA938(&particle->offset, D_002F3D68, &config->offset);
    particle->origin.x = args->position.x + particle->offset.x * -0.5f;
    particle->origin.y = args->position.y + particle->offset.y * -0.5f;
    particle->origin.z = args->position.z + particle->offset.z * -0.5f;
    particle->sample_position = position;
    particle->callbacks = D_0016FF60;
    particle->config = config;
    particle->f220 = config->f04;
    particle->f228 = 1.0f;
    particle->f224 = config->f08;
    func_0E98E8(&particle->rotation);
    particle->f22C = 0;
    particle->flag = 0;
    particle->reset = 0;
    particle->type = args->type;
    if (args->flags & 1)
        particle->flag = 2;

    state = D_0016FF50.table;
    end = state + D_0016FF50.count;
    for (; state != end; ++state)
        if (state->init)
            state->init(particle);

    func_0FCF28(particle->child);
    func_0FCF38(&particle->rotation, particle->child);
    func_0E8948(&source, particle->orientation);
    source.position = particle->position;
    func_0EC3A0(&transform, &particle->rotation, &source);
    scale = particle->scale;
    func_0ECD00(&particle->transform, 0, &transform, scale, scale, scale);
    particle->counts[2] = 0;
    particle->counts[0] = 0;
    particle->counts[1] = 0;
    func_13EB00(particle->model, D_0015C808, &particle->transform,
                D_0016FF10, &transform.axis[2]);
    func_12A020(particle->effect, &D_002EFA00, &particle->transform);
    func_11DDA0(particle->animation, &D_002EFA20);

    particle->sound = 0;
    x = D_00177D78.position.x - particle->transform.position.x;
    y = D_00177D78.position.y - particle->transform.position.y;
    z = D_00177D78.position.z - particle->transform.position.z;
    sound = (SoundObject *)(D_002F2FE0 + 0x1A4);
    if (!(*(float *)(D_002F2FE0 + 0x1B4) < x * x + y * y + z * z)) {
        params = &D_0015D5C8[21];
        func_12B2C0(21, sound, &particle->transform.position, &particle->sound,
                    params->volume, params->pitch, params->distance, params->fade);
    }

    particle->state = *initial_state;
    state = &D_0016FF50.table[particle->state];
    if (state->enter)
        state->enter(particle);
}
