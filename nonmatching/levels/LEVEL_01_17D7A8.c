/* LEVEL_01:0x17D7A8. Emit secondary particles from a group list. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float activation;
    char pad_04[0xC];
    Vec3 position;
    char pad_1C[0x18];
    const void *transform;
} Particle;

typedef struct Group {
    char pad_00[4];
    struct Group *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
    char pad_10[3];
    unsigned char phase;
} Group;

typedef struct {
    char pad_00[0x3C];
    int level;
} Gadget;

typedef struct {
    char pad_00[0x1DD];
    unsigned char enabled;
    char pad_1DE[0x72];
} Slot;

typedef struct {
    char pad_00[0x40];
    int secondary;
    int first_config;
    int second_config;
    int third_config;
} EmitConfig;

typedef struct {
    float scale;
    Vec3 position;
    const void *config;
} Secondary;

extern int D_00235238;
extern Slot D_00395FE0[4];
extern unsigned int D_001F3FB8;
extern unsigned int D_00208594;
extern float D_00208590;
extern EmitConfig D_00396AC0;
extern Vec3 D_00207F80;
extern char D_00207F90[];
extern char D_002080A8[];
extern Vec3 D_00207FE0;
extern char D_00207FF0[];
extern Vec3 D_00208040;
extern char D_00208050[];

extern int rand(void);
extern float fabsf(float value);
extern int func_024628(int slot, int index);
extern void func_125E78(Vec3 *output, const void *matrix, const Vec3 *input);
extern void func_1E6DF0(int index, const void *config, const Vec3 *position,
                        int count, float blend, float delta);
extern void *func_097658(char *allocated, int index, int count);
extern void func_1E7B88(int index, const void *config, const Vec3 *position,
                        int count, float blend, float delta);

static __inline__ float Step(float value)
{
    float quotient = (float)(int)(value * 7.826379260222893e-06f);
    return fabsf((value - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

void func_17D7A8(Group *head)
{
    const Gadget *gadget = (const Gadget *)func_024628(11, D_00235238);
    int level = gadget->level;
    Group *group;
    float selection;
    float emission;
    int interval;
    int phase;
    int countdown;

    if (!D_00395FE0[level > 2 ? 3 : level].enabled)
        return;
    if (D_001F3FB8 >= D_00208594) {
        D_00208590 = (float)rand();
        D_00208594 = D_001F3FB8 + (rand() % 10 + 10);
    }
    selection = D_00208590;
    emission = (float)rand();
    selection = Step(selection);
    interval = (int)(selection * 4.6566128730773926e-09f + 10.0f);
    phase = head->phase + 1;
    group = head->next;
    selection = Step(selection);
    countdown = phase + (int)((float)phase * selection * 4.656612873077393e-10f);

    while (group != head) {
        Particle *base = group->particles;
        Particle *particle = base + group->first;
        Particle *end = particle + group->count;

        do {
            if ((countdown - (particle - base)) % interval == 0) {
                float activation = particle->activation;

                if (0.5f < activation) {
                    emission = Step(emission);
                    if (((activation * activation * -5.0f + 5.0f)
                         * 4.656612873077393e-10f) * emission < 1.0f) {
                        Vec3 position;
                        Secondary *secondary;
                        int allocated;

                        if (particle->transform)
                            func_125E78(&position, particle->transform, &particle->position);
                        else {
                            position.x = particle->position.x;
                            position.y = particle->position.y;
                            position.z = particle->position.z;
                        }

                        emission = Step(emission);
                        position.x += emission * 9.313225884932663e-11f + -0.1f;
                        emission = Step(emission);
                        position.y += emission * 9.313225884932663e-11f + -0.1f;
                        emission = Step(emission);
                        position.z += emission * 9.313225884932663e-11f + -0.1f;

                        D_00207F80 = position;
                        func_1E6DF0(D_00396AC0.first_config, D_00207F90, &D_00207F80, 1, 0.0f, 0.0f);
                        secondary = func_097658((char *)&allocated, D_00396AC0.secondary, 1);
                        if (allocated != 0) {
                            secondary->scale = 1.0f;
                            secondary->position = position;
                            secondary->config = D_002080A8;
                        }
                        D_00207FE0 = position;
                        func_1E6DF0(D_00396AC0.second_config, D_00207FF0, &D_00207FE0, 1, 0.0f, 0.0f);
                        D_00208040 = position;
                        func_1E7B88(D_00396AC0.third_config, D_00208050, &D_00208040, 1, 0.0f, 0.0f);
                    }
                }
                selection = Step(selection);
                interval = (int)(selection * 4.6566128730773926e-09f + 10.0f);
            }
        } while (++particle != end);
        group = group->next;
        countdown = phase + (countdown - (particle - base)) % interval;
    }
}
