/* RAC5 role
 * Symbol: func_182E70
 * Name: UpdateElectricSpark
 * Kind: descriptive
 * Subsystem: Level objects / Spark
 * Confidence: high
 * Behavior: Per-frame update of an electric spark that follows a closed
 *   path. It starts its looping sound once, moves along the path, draws two
 *   glows sized by its radius and a random burst of particles around itself,
 *   and applies a hit to the hero, or to the partner object when the hero
 *   lacks a state flag, if the shape touches the spark. When the spark emits a
 *   trail, it requests one trail record and links it to its own flags.
 * Evidence: The class callback table names this function Lvl09Spark::update;
 *   func_014F30 follows the path, func_0D94F0 starts particles, func_01E7A0
 *   and func_10CA08 test shapes and mesh, func_038170 damages the hero and the
 *   damage comes from the tuning table D_00203A00. The meaning of player flag
 *   0x40000000000 is not known.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x1842D0
 */

/* LEVEL_09.REL:0x1842D0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char count;
    char pad01[3];
    void *items;
} Shapes;

typedef struct {
    char pad00[0x10];
    Shapes *shapes;
    void *mesh;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
} Model;

typedef struct {
    void *path;
    int pad04;
    float speed;
    unsigned char emits;
} Params;

typedef struct Voice Voice;

typedef struct {
    float radius;
    Vec3 lead;
    float light;
    Voice *voice;
    unsigned char node;
    unsigned char detached;
    unsigned char released;
} State;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0xE];
    Params *params;
    State *state;
} Actor;

typedef struct {
    char pad00[0x59C];
    Actor *actor;
    char pad5A0[0x3C0];
    unsigned long flags;
} Player;

typedef struct {
    char pad00[0x14];
    float f14, f18, f1C, f20;
} Sound;

typedef struct {
    unsigned int count;
    char pad04[0xC];
    unsigned int startColor;
    unsigned int endColor;
    float lifeMin;
    float lifeMax;
    float width;
    float height;
    float spin;
    float sizeMin;
    float sizeMax;
} SparkEffect;

typedef struct {
    Actor *owner;
    unsigned char *detached;
    unsigned char *released;
    float *light;
} Trail;

typedef struct {
    char pad00[0x20];
    float values[1][4][4];
} Tuning;

extern int D_001DDDB8;
extern int D_001F254C;
extern unsigned int D_001F2550;
extern Sound *D_001F2554;
extern Tuning D_00203A00;
extern int D_002043F0;
extern const SparkEffect D_0020C978;
extern Player D_0021C8C0;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_014F30(Vec4 *position, Vec3 *lead, void *path, unsigned char *node, int closed, float *progress, float step,
                       float scale);
extern Actor *func_019770(void);
extern int func_0198A0(int element, int kind, Vec4 *position, Vec4 *direction, Actor *source, float damage, float lift);
extern int func_01E7A0(Vec4 *point, float radius, void *items, int count, Actor *actor);
extern int func_027298(void);
extern int func_038170(int element, int kind, Vec4 *position, Vec4 *direction, Actor *source, float damage);
extern void func_07D450(Actor *actor, int sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern Trail *func_093ED8(int *granted, int pool, int count);
extern void func_0983E8(Vec4 *position, unsigned int texture, int color, int mode, float width, float height);
extern void func_0D94F0(int kind, Vec4 *position, Vec4 *direction, float life, float width, float height,
                        unsigned int startColor, unsigned int endColor, float spin, float size, int emits, float light, int a,
                        int b);
extern int func_10CA08(Vec4 *point, float radius, void *mesh, Actor *actor);

static __inline__ void Play(Actor *actor, Sound *sound, Voice **handle)
{
    if (sound != 0)
        func_07D450(actor, (int)sound, handle, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void RandomDirection(Vec4 *out)
{
    float angle, cosine, sine, radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *base, const Vec4 *v, float scale)
{
    float x = v->x * scale;
    float y = v->y * scale;
    float z = v->z * scale;

    out->x = base->x + x;
    out->y = base->y + y;
    out->z = base->z + z;
}

static __inline__ int IsTouching(Actor *actor, Vec4 *point, float radius)
{
    Part *part = &actor->model->parts[actor->part];

    if (part->shapes)
        return (unsigned char)func_01E7A0(point, radius, part->shapes->items, part->shapes->count, actor);
    return (unsigned char)func_10CA08(point, radius, part->mesh, actor);
}

static __inline__ float GetTuning(int column)
{
    return D_00203A00.values[D_002043F0 - 1][func_027298()][column];
}

void func_182E70(Actor *actor)
{
    Params *params = actor->params;
    State *state = actor->state;

    if (state->voice == 0)
        Play(actor, D_001F2554, &state->voice);
    if (actor->mode == 0) {
        Vec4 direction;
        Vec4 point;
        unsigned int i;
        Player *player;
        Actor *partner;

        func_014F30(&actor->position, &state->lead, params->path, &state->node, 1, 0, params->speed, 1.2f);
        func_0983E8(&actor->position, D_001F2550, 0x5520D8E3, 0, state->radius * 0.5f, state->radius * 0.5f);
        func_0983E8(&actor->position, D_001F2550, 0x552085E3, 0, state->radius * 1.5f, state->radius * 1.5f);
        for (i = 0; i < D_0020C978.count; i++) {
            float life, size;

            RandomDirection(&direction);
            AddScaled(&point, &actor->position, &direction, state->radius);
            life = RandomRange(D_0020C978.lifeMin, D_0020C978.lifeMax);
            size = RandomRange(D_0020C978.sizeMin, D_0020C978.sizeMax);
            func_0D94F0(3, &point, &direction, life * state->radius, D_0020C978.width * state->radius, D_0020C978.height,
                        D_0020C978.startColor, D_0020C978.endColor, D_0020C978.spin, size * state->radius, params->emits,
                        state->light, 3, 1);
        }
        if (D_001DDDB8 & 0xF) {
            RandomDirection(&direction);
            AddScaled(&point, &actor->position, &direction, state->radius);
            func_0D94F0(3, &point, &direction, (0.10000001f * STEP), D_0020C978.width * state->radius, 0.01f, D_0020C978.startColor,
                        D_0020C978.endColor, D_0020C978.spin, 0.33f, params->emits, state->light, 3, 0);
        }
        player = &D_0021C8C0;
        if (IsTouching(player->actor, &actor->position, state->radius)) {
            float damage = GetTuning(2);

            func_038170(0, 1, &actor->position, &actor->forward, actor, damage);
        }
        if (!(player->flags & 0x40000000000UL)) {
            partner = func_019770();
            if (partner && partner->model->parts && IsTouching(partner, &actor->position, state->radius)) {
                float damage = GetTuning(2);

                func_0198A0(0, 1, &actor->position, &actor->forward, actor, damage, 0.0f);
            }
        }
    }
    if (params->emits) {
        if (state->detached) {
            int granted = 0;
            Trail *trail = func_093ED8(&granted, D_001F254C, 1);

            trail->detached = &state->detached;
            trail->released = &state->released;
            trail->owner = actor;
            trail->light = &state->light;
            state->detached = 0;
        }
        state->released = 0;
    }
}
