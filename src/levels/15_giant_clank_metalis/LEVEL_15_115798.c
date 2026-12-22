/* RAC5 role
 * Symbol: func_115798
 * Name: EmitBeamTrails
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: medium
 * Behavior: Feeds the particle effects of a beam between two points. When no
 *   beam record is given it allocates one, starts its three counters at random
 *   fractions and returns 0 if none is free. It places the light of the beam
 *   at the second point, then adds the length times a rate to each counter,
 *   emits the whole number of particles in three particle systems and keeps
 *   the fraction. The length used is at least the minimum range of the setup.
 *   It returns the beam record.
 * Evidence: func_080558 allocates the record and func_07B5A8 the light, both
 *   with a success flag. func_12CBA8, func_12ED58 and func_11C128 each receive
 *   a system, a block with both end points and the setup values, the particle
 *   count, the offset of the first particle and the spacing. The visible look
 *   of the three systems is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x115798, LEVEL_21.REL + 0x115798; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x115798 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float rate;
    float a;
    float b;
    float c;
    float d;
    char table[0x30];
    float spacing;
} SparkSetup;

typedef struct {
    float rate;
    float a;
    float b;
    float c;
    float d;
    char table[0x34];
    float spacing;
} SmokeSetup;

typedef struct {
    float rate;
    float a;
    float b;
    char pad_0C[4];
    char table[0x38];
    char shape[0x24];
    float spacing;
} RibbonSetup;

typedef struct {
    float range;
    SparkSetup spark;
    SmokeSetup smoke;
    RibbonSetup ribbon;
    char light[4];
} BeamSetup;

typedef struct {
    Vec3 from;
    Vec3 to;
    float a;
    float b;
    float c;
    float d;
    int flags;
    char *table;
} TrailParams;

typedef struct {
    Vec3 from;
    Vec3 to;
    float a;
    float b;
    char *table;
    char *shape;
} RibbonParams;

typedef struct {
    char pad_00[0x1C];
    int spark;
    int smoke;
    int ribbon;
    int light;
    BeamSetup *setup;
} Emitter;

typedef struct {
    char pad_00[4];
    unsigned char state;
    float spark;
    float smoke;
    float ribbon;
} Beam;

typedef struct {
    float strength;
    Vec3 position;
    char *setup;
} Light;

extern int rand(void);
extern float floorf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern Beam *func_080558(int *ok, Emitter *emitter, int count);
extern Light *func_07B5A8(int *ok, int handle, int count);
extern void func_12CBA8(int system, TrailParams *params, int count, float first, float spacing);
extern void func_12ED58(int system, TrailParams *params, int count, float first, float spacing);
extern void func_11C128(int system, RibbonParams *params, int count, float first, float spacing);

static __inline__ float Random(void)
{
    return (float)rand() * 4.6566123e-10f;
}

static __inline__ float Max(float a, float b)
{
    return (b + a + fabsf(a - b)) * 0.5f;
}

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    float square = x * x + y * y + z * z;

    return sqrtf(square);
}

static __inline__ void AddLight(int handle, const Vec3 *position, char *setup)
{
    int ok;
    Light *light = func_07B5A8(&ok, handle, 1);

    if (ok) {
        light->strength = 1.0f;
        light->position = *position;
        light->setup = setup;
    }
}

Beam *func_115798(Emitter *emitter, Vec3 *from, Vec3 *to, int flags, Beam *beam)
{
    BeamSetup *setup = emitter->setup;
    float length;
    float scale;

    if (beam == 0) {
        int ok;

        beam = func_080558(&ok, emitter, 1);
        if (!ok)
            return 0;
        beam->spark = Random();
        beam->smoke = Random();
        beam->ribbon = Random();
        beam->state = 0;
    }
    length = Max(setup->range, Distance(to, from));
    scale = 1.0f / length;
    if (emitter->light != -1)
        AddLight(emitter->light, to, setup->light);
    {
        TrailParams params;
        int system;
        float spacing;
        float amount;
        float old;
        float total;
        float whole;

        amount = setup->spark.rate * length;
        spacing = setup->spark.spacing * scale;
        params.a = setup->spark.a;
        params.b = setup->spark.b;
        params.table = setup->spark.table;
        system = emitter->spark;
        params.from = *from;
        params.to = *to;
        params.c = setup->spark.c;
        params.d = setup->spark.d;
        params.flags = flags;
        old = beam->spark;
        total = old + amount;
        whole = floorf(total);
        if (whole > 0.0f) {
            func_12CBA8(system, &params, (int)whole, (1.0f - old) * spacing, spacing);
            beam->spark = total - whole;
        } else {
            beam->spark = total;
        }
    }
    {
        TrailParams params;
        int system;
        float spacing;
        float amount;
        float old;
        float total;
        float whole;

        amount = setup->smoke.rate * length;
        spacing = setup->smoke.spacing * scale;
        params.a = setup->smoke.a;
        params.b = setup->smoke.b;
        params.table = setup->smoke.table;
        system = emitter->smoke;
        params.from = *from;
        params.to = *to;
        params.c = setup->smoke.c;
        params.d = setup->smoke.d;
        params.flags = flags;
        old = beam->smoke;
        total = old + amount;
        whole = floorf(total);
        if (whole > 0.0f) {
            func_12ED58(system, &params, (int)whole, (1.0f - old) * spacing, spacing);
            beam->smoke = total - whole;
        } else {
            beam->smoke = total;
        }
    }
    {
        RibbonParams params;
        int system;
        float spacing;
        float amount;
        float old;
        float total;
        float whole;

        amount = setup->ribbon.rate * length;
        spacing = setup->ribbon.spacing * scale;
        params.a = setup->ribbon.a;
        params.b = setup->ribbon.b;
        params.table = setup->ribbon.table;
        params.shape = setup->ribbon.shape;
        system = emitter->ribbon;
        params.from = *from;
        params.to = *to;
        old = beam->ribbon;
        total = old + amount;
        whole = floorf(total);
        if (whole > 0.0f) {
            func_11C128(system, &params, (int)whole, (1.0f - old) * spacing, spacing);
            beam->ribbon = total - whole;
        } else {
            beam->ribbon = total;
        }
    }
    return beam;
}
