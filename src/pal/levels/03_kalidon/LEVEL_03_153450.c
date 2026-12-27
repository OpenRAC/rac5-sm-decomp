/* RAC5 role
 * Symbol: func_153450
 * Name: SpawnFourPointEffect
 * Kind: descriptive
 * Subsystem: Effects / Particle records
 * Confidence: medium
 * Behavior: Takes one effect record of the given type, copies four caller
 *   points into it, picks a random direction and a random angle between 0.05
 *   and 0.125, and hands the record, the target, the direction and the sine
 *   and cosine of the angle to the placement routine. When no record is free
 *   it credits the player with the type's cost instead, four times that amount
 *   when func_028170 is nonzero.
 * Evidence: func_09F9A0 reports in its first argument how many records it
 *   gave from D_003ACC8C, the cost is read from the 44-byte entry of
 *   D_00236740 and func_04B870 adds an amount to the global counter clamped at
 *   99999999. The meaning of the four points and the class of the record are
 *   unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x154788
 */

/* LEVEL_03.REL:0x154788 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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

extern char D_003ACC8C[];
extern Slot D_00236740[];

extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);
extern Rec *func_09F9A0(int *count, char *emitter, int requested);
extern int func_028170(void);
extern void func_04B870(int amount);
extern void func_11FB08(float *out, float a, float b);
extern void func_1510B0(Rec *rec, void *target, float *dir, float s, float c);

/* One step of the 16807 minimal random generator, on a float seed. */
static __inline__ float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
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
    func_11FB08(dir, first, second);
    return seed * 4.6566129e-10f * (hi - lo) + lo;
}

static __inline__ int SlotCost(Slot *slot)
{
    if (func_028170() != 0) {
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

void func_153450(int id, Vec3 *v3, void *target, Vec3 *v0, Vec3 *v1, Vec3 *v2)
{
    int count;
    float dir[3];
    Rec *rec;
    float angle;
    float c;
    float s;

    rec = func_09F9A0(&count, D_003ACC8C, 1);
    if (count == 0) {
        func_04B870(SlotCost(&D_00236740[id]));
        return;
    }
    rec->type_02 = id;
    rec->w_34 = 0;
    rec->w_38 = 0;
    rec->v_04 = *v0;
    rec->v_10 = *v1;
    rec->v_1C = *v2;
    rec->v_28 = *v3;
    angle = RandomAim(dir, (3.0f / 50.0f), (0.125f * STEP));
    c = cosf(angle);
    s = SineFromCosine(angle, c);
    func_1510B0(rec, target, dir, s, c);
}
