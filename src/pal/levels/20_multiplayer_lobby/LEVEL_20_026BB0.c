/* RAC5 role
 * Symbol: func_026BB0
 * Name: StartMenuBeamPair
 * Kind: inferred
 * Subsystem: Menus / Beam effects
 * Confidence: medium
 * Behavior: Starts the two segment effects of one slot. When asked it first
 *   resets both effect objects. It picks a random angle, places the start
 *   point 1.75 units from an anchor in that direction, turns the direction by
 *   a right angle and places the end point 2 units behind the anchor. A random
 *   count from 15 to 29 and a random size from 0.05 to 0.25 are drawn, and
 *   both effects are emitted between the two points, the first with the chosen
 *   style and the second with a fixed one.
 * Evidence: func_05A5F8 emits evenly spaced steps between two points and
 *   func_0C7760 resets an effect object. The caller sets up a preview menu
 *   slot by slot. The names of the styles in D_001235E0 and D_001235C8 are not
 *   known.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x026C30
 */

/* LEVEL_20.REL:0x026C30 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char data[0x5C];
} Beam;

typedef struct {
    char data[0x18];
} BeamStyle;

typedef struct {
    Beam outer[16];
    Beam inner[16];
    Vec3 end[16];
    Vec3 start[16];
} BeamSet;

extern BeamSet D_00138170;
extern Vec3 D_001236A0;
extern BeamStyle D_001235E0[];
extern BeamStyle D_001235C8;
extern int D_00104764;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void func_0C7760(Beam *beam);
extern void func_05A5F8(Beam *beam, int texture, Vec3 *end, Vec3 *start, int segments, BeamStyle *style, float size);

static __inline__ float RandUnit(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandRange(float lo, float range)
{
    return RandUnit() * range + lo;
}

static __inline__ int RandInt(int lo, int n)
{
    return rand() % n + lo;
}

static __inline__ void MulAdd(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

void func_026BB0(int index, int style, int reset)
{
    Vec3 axis;
    float angle;
    float x;
    float size;
    int segments;

    if (reset) {
        func_0C7760(&D_00138170.outer[index]);
        func_0C7760(&D_00138170.inner[index]);
    }
    angle = 2.0f * RandUnit() * 3.1415927410125732f;
    axis.x = cosf(angle);
    axis.y = sinf(angle);
    axis.z = 0.0f;
    MulAdd(&D_00138170.start[index], &D_001236A0, &axis, 1.75f);
    x = axis.x;
    axis.x = axis.y;
    axis.y = -x;
    MulAdd(&D_00138170.end[index], &D_001236A0, &axis, 0.0f);
    D_00138170.end[index].z += 2.0f;
    segments = RandInt(12, 13);
    size = RandRange((0.05000000447034836f * STEP), (0.19999998807907104f * 30.0f / 25.0f));
    func_05A5F8(&D_00138170.outer[index], D_00104764, &D_00138170.end[index], &D_00138170.start[index], segments, &D_001235E0[style], size);
    func_05A5F8(&D_00138170.inner[index], D_00104764, &D_00138170.end[index], &D_00138170.start[index], segments, &D_001235C8, size);
}
