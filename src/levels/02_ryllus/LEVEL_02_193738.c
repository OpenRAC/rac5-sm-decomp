/* RAC5 role
 * Symbol: func_193738
 * Name: SpawnSecondaryParticles
 * Kind: descriptive
 * Subsystem: Weapons / Particles
 * Confidence: medium
 * Behavior: Step of a list of particle groups that belongs to weapon 11.
 *   When the upgrade level of the weapon allows it, a counter picks particles
 *   at random intervals of about 10 to 20; for a picked particle younger than
 *   half its life, a random test weighted by its age decides whether two kinds
 *   of sprites, a spark and a cloud are started at its position plus a small
 *   random offset. The start seed changes only every 10 to 20 frames, so the
 *   choice stays stable for a while.
 * Evidence: func_024F88(11, D_0024C748) returns the weapon record whose
 *   level at 0x3C, limited to 3, selects the 0x250-byte upgrade record in
 *   D_003ADFF0. func_1FBA88 and func_1FC820 are the particle emitters and
 *   func_09DD28 returns room for particles; LEVEL_01_17D638 installs this
 *   function as the callback of an emitter in D_003AEAD0. The weapon and the
 *   names of the effects are not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x193738; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x193738 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float age;
    char pad_04[0xC];
    Vec3 position;
    char pad_1C[0x18];
    const void *matrix;
} Particle;

typedef struct Group {
    struct Group *previous;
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
    char pad_000[0x1DD];
    unsigned char spawns_effects;
    char pad_1DE[0x72];
} Upgrade;

typedef struct {
    char pad_00[0x40];
    int spark;
    int first_sprite;
    int second_sprite;
    int cloud;
} Emitters;

typedef struct {
    float age;
    Vec3 position;
    const void *settings;
} Spark;

extern unsigned int D_00208C38;
extern Vec3 D_0021CF98;
extern char D_0021CFA8[];
extern Vec3 D_0021CFF8;
extern char D_0021D008[];
extern Vec3 D_0021D058;
extern char D_0021D068[];
extern char D_0021D0C0[];
extern float D_0021D5A8;
extern unsigned int D_0021D5AC;
extern int D_0024C748;
extern Upgrade D_003ADFF0[];
extern Emitters D_003AEAD0;

extern int rand(void);
extern float fabsf(float x);
extern Gadget *func_024F88(int gadget, int player);
extern Spark *func_09DD28(int *granted, int emitter, int wanted);
extern void func_12C1D8(Vec3 *out, const void *matrix, const Vec3 *v);
extern void func_1FBA88(int emitter, const void *settings, const Vec3 *position, int wanted, float start, float step);
extern void func_1FC820(int emitter, const void *settings, const Vec3 *position, int wanted, float start, float step);

static inline int Min(int a, int b)
{
    return a < b ? a : b;
}

static inline float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

static inline int RandomIndex(int count)
{
    return rand() % count;
}

static inline int RandomInt(int low, int high)
{
    return RandomIndex(high - low) + low;
}

static inline void EmitSpark(int emitter, const void *settings, const Vec3 *position)
{
    int granted;
    Spark *spark = func_09DD28(&granted, emitter, 1);

    if (granted != 0) {
        spark->age = 1.0f;
        spark->position = *position;
        spark->settings = settings;
    }
}

static inline Upgrade *GetUpgrade(void)
{
    int level = func_024F88(11, D_0024C748)->level;

    return &D_003ADFF0[Min(level, 3)];
}

void func_193738(Group *list)
{
    Group *group;
    float seed;
    float chance;
    int interval;
    int phase;
    int counter;

    if (!GetUpgrade()->spawns_effects)
        return;
    if (D_00208C38 >= D_0021D5AC) {
        D_0021D5A8 = rand();
        D_0021D5AC = D_00208C38 + RandomInt(10, 20);
    }
    seed = D_0021D5A8;
    chance = rand();
    seed = NextSeed(seed);
    interval = seed * 4.656613e-09f + 10.0f;
    phase = list->phase + 1;
    seed = NextSeed(seed);
    counter = phase + (int)(phase * seed * 4.656613e-10f);
    for (group = list->next; group != list; group = group->next) {
        Particle *particles = group->particles;
        Particle *particle = particles + group->first;
        Particle *end = particle + group->count;

        do {
            float age = particle->age;

            if ((counter - (particle - particles)) % interval == 0) {
                if (age > 0.5f) {
                    float value = NextSeed(chance);
                    float weight = (age * age * -5.0f + 5.0f) * 4.656613e-10f;

                    chance = value;
                    if (weight * value < 1.0f) {
                        Vec3 position;

                        if (particle->matrix)
                            func_12C1D8(&position, particle->matrix, &particle->position);
                        else {
                            position.x = particle->position.x;
                            position.y = particle->position.y;
                            position.z = particle->position.z;
                        }
                        chance = NextSeed(chance);
                        position.x += chance * 9.313226e-11f + -0.1f;
                        chance = NextSeed(chance);
                        position.y += chance * 9.313226e-11f + -0.1f;
                        chance = NextSeed(chance);
                        position.z += chance * 9.313226e-11f + -0.1f;
                        D_0021CF98 = position;
                        func_1FBA88(D_003AEAD0.first_sprite, D_0021CFA8, &D_0021CF98, 1, 0.0f, 0.0f);
                        EmitSpark(D_003AEAD0.spark, D_0021D0C0, &position);
                        D_0021CFF8 = position;
                        func_1FBA88(D_003AEAD0.second_sprite, D_0021D008, &D_0021CFF8, 1, 0.0f, 0.0f);
                        D_0021D058 = position;
                        func_1FC820(D_003AEAD0.cloud, D_0021D068, &D_0021D058, 1, 0.0f, 0.0f);
                    }
                }
                seed = NextSeed(seed);
                interval = seed * 4.656613e-09f + 10.0f;
            }
            particle++;
        } while (particle != end);
        counter = phase + (counter - (particle - particles)) % interval;
    }
}
