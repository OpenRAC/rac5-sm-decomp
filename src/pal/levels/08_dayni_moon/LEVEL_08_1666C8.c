/* RAC5 role
 * Symbol: func_1666C8
 * Name: SpawnThrownEffect
 * Kind: descriptive
 * Subsystem: Effects / Spawning
 * Confidence: high
 * Behavior: Takes one record of the effect stream D_003E10CC and fills it
 *   from a transform: a slightly random forward direction, its two
 *   perpendicular vectors and a start position in front of the transform. It
 *   then picks a random angle between 0.05 and 0.125 and starts the effect
 *   with that spread. When no record is free, it only charges the cost of the
 *   effect type from D_00267490.
 * Evidence: func_0AA518 returns the free record, func_136FD0 rotates the
 *   random vector by the transform, func_1388C0 builds the perpendicular
 *   vectors and func_1640A0 receives the sine and cosine of the angle. The
 *   cost is multiplied by four when func_0288B8 is nonzero. The visible
 *   meaning of the effect types is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1679F8
 */

/* LEVEL_08.REL:0x1679F8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[3][4];
    Vec3 pos;
    float w;
} Mat4;

typedef struct {
    char pad_00[2];
    short type_02;
    Vec3 v_04;
    Vec3 v_10;
    Vec3 v_1C;
    Vec3 v_28;
    int w_34;
    int w_38;
} Rec;

typedef struct {
    int pad_00;
    int cost_04;
    char pad_08[0x24];
} Slot;

extern char D_003E10CC[];
extern Slot D_00267490[];

extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);
extern Rec *func_0AA518(int *count, char *emitter, int requested);
extern int func_0288B8(void);
extern void func_052718(int amount);
extern void func_136FD0(Vec3 *out, Mat4 *m, Vec3 *v);
extern void func_1388C0(Vec3 *up, Vec3 *left, Vec3 *normal);
extern void func_132AA0(float *out, float a, float b);
extern void func_1640A0(Rec *rec, void *target, float *dir, float s, float c);

/* One step of the 16807 minimal random generator, on a float seed. */
static __inline__ float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

static __inline__ float Range(float seed, float lo, float hi)
{
    return seed * ((hi - lo) * 4.6566129e-10f) + lo;
}

/* Picks a random direction and returns a random angle between the two limits. */
static __inline__ float RandomAim(float *dir, float lo, float hi)
{
    float seed = (float)rand();
    float first = seed;
    float second;

    seed = NextSeed(seed);
    second = seed;
    seed = NextSeed(seed);
    func_132AA0(dir, first, second);
    return seed * 4.6566129e-10f * (hi - lo) + lo;
}

static __inline__ int SlotCost(Slot *slot)
{
    if (func_0288B8() != 0) {
        return slot->cost_04 << 2;
    }
    return slot->cost_04;
}

static __inline__ float SineFromCosine(float angle, float c)
{
    float s2 = 1.0f - c * c;
    float s = sqrtf(s2);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

static __inline__ void Normalize(Vec3 *o, Vec3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len = sqrtf(len2);
    float inv = 1.0f / len;

    o->x = inv * v->x;
    o->y = inv * v->y;
    o->z = inv * v->z;
}

static __inline__ void RandomVector(Vec3 *v)
{
    float seed = (float)rand();

    v->x = Range(seed, -0.0804f, 0.0804f);
    seed = NextSeed(seed);
    v->y = Range(seed, 0.12f, (0.15f * STEP));
    seed = NextSeed(seed);
    v->z = Range(seed, -0.0804f, 0.0804f);
}

void func_1666C8(int type, Mat4 *transform)
{
    Vec3 aim;
    Vec3 forward;
    float dir[3];
    int count;
    Rec *rec;
    float angle;
    float c;
    float s;

    rec = func_0AA518(&count, D_003E10CC, 1);
    if (count == 0) {
        func_052718(SlotCost(&D_00267490[type]));
        return;
    }
    rec->type_02 = type;
    rec->w_34 = 0;
    rec->w_38 = 0;
    RandomVector(&aim);
    func_136FD0(&forward, transform, &aim);
    Normalize(&rec->v_1C, &forward);
    func_1388C0(&rec->v_04, &rec->v_10, &rec->v_1C);
    rec->v_28.x = transform->pos.x + forward.x * 0.15f;
    rec->v_28.y = transform->pos.y + forward.y * 0.5f;
    rec->v_28.z = transform->pos.z + forward.z * 0.15f;
    angle = RandomAim(dir, (3.0f / 50.0f), (0.125f * STEP));
    c = cosf(angle);
    s = SineFromCosine(angle, c);
    func_1640A0(rec, &forward, dir, s, c);
}
