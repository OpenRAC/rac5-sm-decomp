/* USA LEVEL_15.REL and LEVEL_21.REL at 0x10EB08.
 * Linked with pinned, 1180 of 1188 bytes.
 * 283 differing words by offset, first difference at +0x4.
 * Recover the capture points for the fallback axis and model tables, then
 * compare both divisions and the sqrtf fallback under the measured routes.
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
    int flags;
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
    unsigned char flag08, flag09, flag0A;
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
    int f23C;
    float f240;
    char pad244[0x90];
    ParticleConfig *config;
    const void *callbacks;
    Animation *animation;
    Model models[2];
    float counts[3];
    int parameter;
    char preset_a[0x24];
    Preset preset_b;
    int last_count;
};

typedef struct {
    char pad00[0x18];
    Vec3 fallback_axis;
} SceneBasis;

extern Pool D_002EFDE8;
extern SceneBasis D_002F3D68;
extern CallbackTable D_00170198[];
extern const unsigned char D_001701A0[];
extern char D_002EFED8[];
extern FactorHolder D_002F0340;
extern char D_0015CB10[];
extern float D_002EFE48;
extern Vec3 D_001700A8;
extern char D_0015CB28[];
extern Vec3 D_001700C8[2];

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

void func_10EB08(SpawnArgs *args)
{
    Vec3 sample, sampled_direction;
    Vec3 position, direction, axis;
    Transform transform;
    ParticleConfig *config = args->config;
    float f28 = args->f28;
    SpawnRange *range = args->range;
    int allocated;
    Particle *particle;
    StateCallbacks *state, *end;
    float length_squared, inverse_length, min_scale, span, scale;
    unsigned int i;

    particle = func_080558(&allocated, &D_002EFDE8, 1);
    if (!allocated)
        return;

    func_0FFB58(&sample, &sampled_direction, range->sample,
                (float)args->sample_index / (float)args->sample_count);
    position = args->position;
    direction.x = position.x - sample.x;
    direction.y = position.y - sample.y;
    direction.z = position.z - sample.z;
    length_squared = direction.x * direction.x + direction.y * direction.y
                   + direction.z * direction.z;
    if (length_squared < 2.384185791015625e-7f) {
        axis = D_002F3D68.fallback_axis;
    } else {
        inverse_length = 1.0f / sqrtf(length_squared);
        axis.x = inverse_length * direction.x;
        axis.y = inverse_length * direction.y;
        axis.z = inverse_length * direction.z;
    }

    min_scale = range->minimum_scale;
    span = range->maximum_scale - min_scale;
    scale = min_scale + span * ((float)rand() * 4.656612873077393e-10f);
    func_13B688(&particle->animation);
    particle->f234 = f28;
    func_0EBEC0(&particle->basis.axis[0], &particle->basis.axis[1], &axis);
    particle->basis.axis[2] = axis;
    particle->scale = scale;
    particle->basis.position = position;
    particle->sample_position = sample;
    particle->position = position;
    particle->callbacks = D_001701A0;
    particle->config = config;
    particle->f240 = 1.0f;
    particle->f238 = config->f04;
    func_0E98E8(&particle->rotation);
    particle->f23C = 0;
    particle->flag08 = 0;
    particle->flag0A = 0;
    particle->flag09 = 0;
    particle->parameter = args->parameter;
    func_10D4C0(particle);
    func_13BAF0(D_002EFED8, &particle->animation, &D_002F0340, 0.0f, 1.0f);

    func_0FCF28(particle->child);
    func_0FCF38(&particle->rotation, particle->child);
    func_0FD858(particle->preset_a, (int)config->preset);
    func_0FDA00(&particle->preset_b, (int)D_0015CB10);
    func_0EC3A0(&transform, &particle->rotation, &particle->basis);
    scale = particle->scale;
    func_0ECD00(&particle->transform, 0, &transform, scale, scale, scale);
    scale = D_002EFE48;
    func_0EC9F8(&particle->translated, 0, &particle->transform,
                D_001700A8.x, D_001700A8.y, D_001700A8.z);
    func_0ECE10(0, &particle->translated, scale, scale, scale);
    particle->counts[2] = 0.0f;
    particle->counts[0] = 0.0f;
    particle->counts[1] = 0.0f;
    for (i = 0; i < 2; ++i)
        func_13EB00(particle->models[i].data, D_0015CB28, &particle->transform,
                    &D_001700C8[i].x, &transform.axis[2]);
    particle->last_count = 0;

    state = D_00170198[particle->config->class_index].table;
    end = state + D_00170198[particle->config->class_index].count;
    for (; state != end; ++state)
        if (state->init)
            state->init(particle);
    particle->state = 0;
    state = D_00170198[particle->config->class_index].table;
    if (state->enter)
        state->enter(particle);
}
