/* RAC5 role
 * Symbol: func_168690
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
 * Evidence: func_0226C8(11, D_002026B8) returns the weapon record whose
 *   level at 0x3C, limited to 3, selects the 0x250-byte upgrade record in
 *   D_00364478. func_1B4EA8 and func_1B5C40 are the particle emitters and
 *   func_08CFE0 returns room for particles; LEVEL_01_17D638 installs this
 *   function as the callback of an emitter in D_00364F58. The weapon and the
 *   names of the effects are not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x168690; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x168690 */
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

extern unsigned int D_001C73B8;
extern Vec3 D_001DB4F8;
extern char D_001DB508[];
extern Vec3 D_001DB558;
extern char D_001DB568[];
extern Vec3 D_001DB5B8;
extern char D_001DB5C8[];
extern char D_001DB620[];
extern float D_001DBB08;
extern unsigned int D_001DBB0C;
extern int D_002026B8;
extern Upgrade D_00364478[];
extern Emitters D_00364F58;

extern int rand(void);
extern float fabsf(float x);
extern Gadget *func_0226C8(int gadget, int player);
extern Spark *func_08CFE0(int *granted, int emitter, int wanted);
extern void func_116B28(Vec3 *out, const void *matrix, const Vec3 *v);
extern void func_1B4EA8(int emitter, const void *settings, const Vec3 *position, int wanted, float start, float step);
extern void func_1B5C40(int emitter, const void *settings, const Vec3 *position, int wanted, float start, float step);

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
    Spark *spark = func_08CFE0(&granted, emitter, 1);

    if (granted != 0) {
        spark->age = 1.0f;
        spark->position = *position;
        spark->settings = settings;
    }
}

static inline Upgrade *GetUpgrade(void)
{
    int level = func_0226C8(11, D_002026B8)->level;

    return &D_00364478[Min(level, 3)];
}

void func_168690(Group *list)
{
    Group *group;
    float seed;
    float chance;
    int interval;
    int phase;
    int counter;

    if (!GetUpgrade()->spawns_effects)
        return;
    if (D_001C73B8 >= D_001DBB0C) {
        D_001DBB08 = rand();
        D_001DBB0C = D_001C73B8 + RandomInt(10, 20);
    }
    seed = D_001DBB08;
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
                            func_116B28(&position, particle->matrix, &particle->position);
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
                        D_001DB4F8 = position;
                        func_1B4EA8(D_00364F58.first_sprite, D_001DB508, &D_001DB4F8, 1, 0.0f, 0.0f);
                        EmitSpark(D_00364F58.spark, D_001DB620, &position);
                        D_001DB558 = position;
                        func_1B4EA8(D_00364F58.second_sprite, D_001DB568, &D_001DB558, 1, 0.0f, 0.0f);
                        D_001DB5B8 = position;
                        func_1B5C40(D_00364F58.cloud, D_001DB5C8, &D_001DB5B8, 1, 0.0f, 0.0f);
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
