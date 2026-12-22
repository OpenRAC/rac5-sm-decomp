/* RAC5 role
 * Symbol: func_0FB7B8
 * Name: SpawnImpactEffects
 * Kind: descriptive
 * Subsystem: Giant Clank / Effects
 * Confidence: medium
 * Behavior: Runs the effects of one impact point: marks the position with
 *   func_114BB0 and, when the point is above -1, runs the area check with two
 *   squared radii, emits particles for a random time at the configured rate
 *   and plays sound 42 when the listener is close enough.
 * Evidence: func_125990 fills ring particles from the emitter record
 *   {source, configuration}, the leftover of the rate stays in the phase
 *   accumulator, and func_12B2C0 receives entry 42 of the tables D_002F2FE0
 *   and D_0015D5C8 after the distance test. What func_011E40 does to the actor
 *   it finds is not established here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FB7B8, LEVEL_21.REL + 0x0FB7B8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FB7B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x24];
    Vec3 pos;
    float height;
} Impact;

typedef struct {
    char pad_00[0x3C];
    unsigned int kind;
    char pad_40[8];
    float inner;
    float outer;
    float f50;
    float f54;
    float f58;
    float f5C;
    char pad_60[0xF8 - 0x60];
    float min_time;
    float max_time;
    float rate;
    int particle;
} Setup;

typedef struct {
    char pad_00[0x38];
    Setup *setup;
    char pad_3C[0x20];
    void *pool;
} Launcher;

typedef struct {
    Impact *source;
    int *config;
} Emitter;

typedef struct {
    float value;
} Phase;

typedef struct {
    void *sound;
    void *next;
    void *prev;
    int voice_count;
    float range_squared;
} SoundGroup;

typedef struct {
    char pad_00[8];
    float pitch;
    float inner_range;
    float outer_range;
    char pad_14[0x14];
    float volume;
} SoundInfo;

typedef struct {
    float axes[12];
    Vec3 pos;
} Listener;

extern SoundGroup D_002F2FE0[];
extern SoundInfo D_0015D5C8[];
extern Listener D_00177D78;

extern int rand(void);
extern float floorf(float x);
extern void func_114BB0(unsigned int index, Vec3 *pos);
extern void func_011E40(Vec3 *pos, float a, float b, float c, float d, float e, float f);
extern void func_125990(void *pool, Emitter *emitter, int n, float a, float b);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *pos, void **out, float inner_range, float outer_range,
                         float volume, float pitch);

static __inline__ float RandRange(float low, float high)
{
    float span = high - low;

    return low + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ float RandUnit(void)
{
    return (float)rand() * 4.6566123179658803e-10f;
}

static __inline__ float DistanceSquared(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void StartPhase(Phase *phase, float value)
{
    phase->value = value;
}

static __inline__ void Emit(void *pool, Phase *phase, Emitter *emitter, float rate, float time)
{
    float step;
    float old;
    float total;
    float n;

    if (rate != 0.0f)
        step = 1.0f / rate;
    else
        step = 0.0f;
    old = phase->value;
    total = old + rate * time;
    n = floorf(total);
    if (n > 0.0f) {
        func_125990(pool, emitter, (int)n, (1.0f - old) * step, step);
        phase->value = total - n;
    } else {
        phase->value = total;
    }
}

static __inline__ void PlaySound(int sound, Vec3 *pos, void **out)
{
    SoundGroup *group = &D_002F2FE0[sound];
    SoundInfo *info;
    Listener *listener = &D_00177D78;

    if (DistanceSquared(&listener->pos, pos) > group->range_squared)
        return;
    info = &D_0015D5C8[sound];
    func_12B2C0(sound, group, pos, out, info->inner_range, info->outer_range, info->volume, info->pitch);
}

void func_0FB7B8(Launcher *launcher, Impact *impact)
{
    Setup *setup;
    Emitter emitter;
    Phase phase;
    float time;

    setup = launcher->setup;
    func_114BB0(setup->kind, &impact->pos);
    if (impact->height > -1.0f) {
        func_011E40(&impact->pos, setup->inner * setup->inner, setup->outer * setup->outer, setup->f50, setup->f54,
                    setup->f58, setup->f5C);
        emitter.source = impact;
        emitter.config = &setup->particle;
        time = RandRange(setup->min_time, setup->max_time);
        StartPhase(&phase, RandUnit());
        Emit(launcher->pool, &phase, &emitter, setup->rate, time);
        PlaySound(42, &impact->pos, 0);
    }
}
