/* RAC5 role
 * Symbol: func_1627D8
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
 * Evidence: func_022400(11, D_00201138) returns the weapon record whose
 *   level at 0x3C, limited to 3, selects the 0x250-byte upgrade record in
 *   D_0035FFC8. func_1B7AC8 and func_1B8860 are the particle emitters and
 *   func_090580 returns room for particles; LEVEL_01_17D638 installs this
 *   function as the callback of an emitter in D_00360AA8. The weapon and the
 *   names of the effects are not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1627D8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1627D8 */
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

extern unsigned int D_001C4C38;
extern Vec3 D_001D8F50;
extern char D_001D8F60[];
extern Vec3 D_001D8FB0;
extern char D_001D8FC0[];
extern Vec3 D_001D9010;
extern char D_001D9020[];
extern char D_001D9078[];
extern float D_001D9560;
extern unsigned int D_001D9564;
extern int D_00201138;
extern Upgrade D_0035FFC8[];
extern Emitters D_00360AA8;

extern int rand(void);
extern float fabsf(float x);
extern Gadget *func_022400(int gadget, int player);
extern Spark *func_090580(int *granted, int emitter, int wanted);
extern void func_11BA10(Vec3 *out, const void *matrix, const Vec3 *v);
extern void func_1B7AC8(int emitter, const void *settings, const Vec3 *position, int wanted, float start, float step);
extern void func_1B8860(int emitter, const void *settings, const Vec3 *position, int wanted, float start, float step);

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
    Spark *spark = func_090580(&granted, emitter, 1);

    if (granted != 0) {
        spark->age = 1.0f;
        spark->position = *position;
        spark->settings = settings;
    }
}

static inline Upgrade *GetUpgrade(void)
{
    int level = func_022400(11, D_00201138)->level;

    return &D_0035FFC8[Min(level, 3)];
}

void func_1627D8(Group *list)
{
    Group *group;
    float seed;
    float chance;
    int interval;
    int phase;
    int counter;

    if (!GetUpgrade()->spawns_effects)
        return;
    if (D_001C4C38 >= D_001D9564) {
        D_001D9560 = rand();
        D_001D9564 = D_001C4C38 + RandomInt(10, 20);
    }
    seed = D_001D9560;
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
                            func_11BA10(&position, particle->matrix, &particle->position);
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
                        D_001D8F50 = position;
                        func_1B7AC8(D_00360AA8.first_sprite, D_001D8F60, &D_001D8F50, 1, 0.0f, 0.0f);
                        EmitSpark(D_00360AA8.spark, D_001D9078, &position);
                        D_001D8FB0 = position;
                        func_1B7AC8(D_00360AA8.second_sprite, D_001D8FC0, &D_001D8FB0, 1, 0.0f, 0.0f);
                        D_001D9010 = position;
                        func_1B8860(D_00360AA8.cloud, D_001D9020, &D_001D9010, 1, 0.0f, 0.0f);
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
