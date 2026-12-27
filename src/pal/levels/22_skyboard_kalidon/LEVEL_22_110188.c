/* RAC5 role
 * Symbol: func_110188
 * Name: ActivateAirRaceMine
 * Kind: inferred
 * Subsystem: Air race / Mine
 * Confidence: medium
 * Behavior: Sets up a mine when it is activated. Returns -1 when func_1312C8
 *   rejects the group of the setup record. Otherwise it stores the current
 *   position twice, picks a random unit axis, builds a small rotation around
 *   it and derives a start heading at a right angle to the axis. It then sets
 *   random phases and random levels, clears the counters and flags, calls
 *   func_110DF8 with the current mode and 1, and returns 1.
 * Evidence: The type table of the level lists this body as the activate
 *   callback of AirRaceMine. func_0FCF78 builds a rotation from an axis and an
 *   angle, D_00175308 is crossed with the axis and D_00175328 is the fallback
 *   when both are equal. The meaning of the phase and level values is not
 *   established.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x1113E0
 */

/* LEVEL_22.REL:0x1113E0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    int kind;
    char pad_24[0x10];
} Part;

typedef struct {
    int count;
    Part *parts;
} Class;

typedef struct {
    char pad_00[0xC];
    unsigned char variant;
    unsigned char group;
} Setup;

typedef struct {
    char pad_000[0xF0];
    float spin[16];
    Vec3 position;
    Vec3 home;
    char pad_148[0xC];
    Vec3 heading;
    char pad_160[0x60];
    float levels[4];
    float phases[2];
    float field_1D8;
    float field_1DC;
    char pad_1E0[0xC];
    float field_1EC;
    int field_1F0;
    int field_1F4;
    unsigned char flags[4];
    unsigned char field_1FC;
    unsigned char field_1FD;
    int field_200;
    char pad_204[8];
    int field_20C;
} State;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    Class *class;
    unsigned char part;
    unsigned char mode;
    char pad_46[0xE];
    Setup *setup;
    State *state;
} Obj;

extern const Vec3 D_00175308;
extern const Vec3 D_00175328;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern float fmodf(float x, float y);
extern int func_1312C8(unsigned int group);
extern void func_0FCF78(float *matrix, Vec3 *axis, float angle);
extern void func_110DF8(Obj *o, int mode, int flag);

static __inline__ float Random01(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    return Random01() * (high - low) + low;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-7f)) {
        float k = 1.0f / sqrtf(square);

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static __inline__ void RandomDirection(Vec3 *v)
{
    float angle;
    float c;
    float sineSquare;
    float sine;
    float radiusSquare;
    float radius;

    v->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-9f - 3.1415927f;
    c = cosf(angle);
    sineSquare = 1.0f - c * c;
    sine = sqrtf(sineSquare);
    if (angle < 0.0f)
        sine = -sine;
    radiusSquare = 1.0f - v->z * v->z;
    radius = sqrtf(radiusSquare);
    v->x = c * radius;
    v->y = sine * radius;
}

static __inline__ int IsNear(float a, float b)
{
    unsigned char near;

    return near = fabsf(a - b) <= 1e-05f;
}

static __inline__ int IsSame(const Vec3 *a, const Vec3 *b)
{
    unsigned char same;

    return same = IsNear(a->x, b->x) && IsNear(a->y, b->y) && IsNear(a->z, b->z);
}

static __inline__ float RandomBelow(float high)
{
    return Random01() * high;
}

int func_110188(Obj *o)
{
    Setup *setup = o->setup;
    State *st = o->state;
    Vec3 axis;
    float base;
    int i;

    if (func_1312C8(setup->group) == 0)
        return -1;
    Copy(&st->position, &o->pos);
    Copy(&st->home, &o->pos);
    RandomDirection(&axis);
    Normalize(&axis);
    func_0FCF78(st->spin, &axis, (0.026179941f * STEP));
    if (!IsSame(&axis, &D_00175308))
        Cross(&st->heading, &D_00175308, &axis);
    else
        Copy(&st->heading, &D_00175328);
    Normalize(&st->heading);
    if (setup->variant == 2)
        setup->variant = o->class->parts[o->part].kind != 0x5B064E10;
    st->field_200 = 0;
    st->field_1EC = -1.0f;
    st->field_1DC = Random01() * 0.25f;
    base = RandomBelow(5.0f);
    for (i = 0; i < 2; i++)
        st->phases[i] = fmodf(base + i * 5.0f * 0.5f, 5.0f);
    st->field_1D8 = Random01() * 2.0f;
    for (i = 0; i < 4; i++) {
        st->levels[i] = RandomRange(0.001f, 1.0f);
        st->flags[i] = 0;
    }
    st->field_1FC = 0;
    st->field_1FD = 0;
    st->field_1F0 = 0;
    st->field_1F4 = 0;
    st->field_20C = 0;
    func_110DF8(o, o->mode, 1);
    return 1;
}
