/* RAC5 role
 * Symbol: func_195C48
 * Name: BreakShowcase
 * Kind: descriptive
 * Subsystem: Level objects / Showcase
 * Confidence: high
 * Behavior: Breaks the showcase object. It calls an optional callback of its
 *   state, plays the break sound with four stored values, sets the object's
 *   state byte and two flags, marks its linked part, and emits a tunable
 *   number of glass particles at random places around an offset, thrown
 *   backwards with random speed, size, turn and spin. At the end it releases
 *   the object's grid node if it still holds one.
 * Evidence: The update callback of the class Lvl3Showcase at
 *   LEVEL_03:0x195BE8 and the hit handler at LEVEL_03:0x195B58 call this
 *   function when the object is still whole. func_0807B0 plays a sound,
 *   func_0E4A30 emits one line particle and func_095488 frees a grid node.
 *   That the particles look like glass is only inferred from the class name.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x195C48; one complete USA placement
 */

/* LEVEL_03.REL:0x195C48 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;

typedef struct {
    unsigned short handle;
    unsigned char mode;
    unsigned char wide;
    Object *owner;
    void (*notify)(void *data);
    void *data;
} ShowcaseState;

typedef struct {
    char pad00[0x61];
    unsigned char flags;
} Part;

typedef struct {
    Part *part;
} ShowcaseSetup;

struct Object {
    Vec4 rows[4];
    char pad40[5];
    unsigned char state;
    char pad46[0xE];
    ShowcaseSetup *setup;
    ShowcaseState *data;
    char pad5C[8];
    int flags;
};

typedef struct {
    char pad00[0x14];
    float ratios[4];
} Sound;

typedef struct {
    char pad00[0x68];
} Grid;

extern Vec3 D_002214A0;
extern float D_002214B8;
extern float D_002214BC;
extern float D_002214C0;
extern float D_002214C4;
extern float D_002214C8;
extern float D_002214CC;
extern float D_002214D0;
extern float D_002214D4;
extern float D_002214D8;
extern unsigned int D_002214DC;
extern float D_002214E0;
extern unsigned int D_002214E4;
extern Sound *D_002214EC;
extern float D_003B1EA8;
extern float D_003B1EAC;
extern Grid D_0024A578[];

extern int rand(void);
extern void func_0807B0(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_095488(Grid *grid, unsigned int handle);
extern void func_124060(Vec3 *out, const Object *matrix, const Vec3 *point);
extern void func_0E4A30(int blend, Vec3 *start, Vec3 *end, float size, float growth, float frames_a, float frames_b,
                        float turn, float spin, unsigned int color, float alpha, int mode, int texture, float rate,
                        int unread, int alternate, int kind, unsigned int tint);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * 4.6566129e-10f);
}

static __inline__ float RandomSpread(float spread)
{
    return RandomRange(spread, -spread);
}

static __inline__ void Add(Vec3 *v, const Vec3 *b)
{
    v->x += b->x;
    v->y += b->y;
    v->z += b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec4 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void Release(Grid *grid, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_095488(grid, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ void SpawnShard(Vec3 *position, Vec3 *velocity, float size, float growth, float frames_a, float frames_b, float turn,
                                  float spin, unsigned int color, int texture, float rate, unsigned int tint)
{
    func_0E4A30(0, position, velocity, size, growth, frames_a, frames_b, turn, spin, color, 1.0f, 1, texture, rate, 1, 0, 0, tint);
}

void func_195C48(Object *object)
{
    ShowcaseSetup *setup = object->setup;
    ShowcaseState *state;
    unsigned int i;

    if (object->data->notify)
        object->data->notify(object->data->data);
    if (D_002214EC)
        func_0807B0(object, D_002214EC, 0, 0, 0, 0, 0, 1, D_002214EC->ratios[0], D_002214EC->ratios[1],
                    D_002214EC->ratios[2], D_002214EC->ratios[3]);
    object->state = 1;
    object->flags |= 0x28;
    setup->part->flags |= 1;
    for (i = 0; i < D_002214E4; i++) {
        Vec3 position;
        Vec3 velocity;
        float rate;
        float turn;
        float spin;
        float size;

        position.x = 0.0f;
        position.y = RandomSpread(D_003B1EA8);
        position.z = RandomSpread(D_003B1EAC);
        Add(&position, &D_002214A0);
        func_124060(&position, object, &position);
        Scale(&velocity, &object->rows[0], -D_002214B8);
        velocity.y += RandomSpread(D_002214BC);
        velocity.z += RandomSpread(D_002214C0);
        rate = RandomSpread(D_002214E0);
        turn = RandomSpread(D_002214D4);
        spin = RandomSpread(D_002214D8);
        size = RandomSpread(D_002214C4);
        SpawnShard(&position, &velocity, size, D_002214C8, D_002214CC, D_002214D0, turn, spin, D_002214DC,
                   (i & 1) ? 0x11 : 0x12, rate, 0xFFFFFFFF);
    }
    state = object->data;
    Release(&D_0024A578[state->wide], &state->handle);
}
