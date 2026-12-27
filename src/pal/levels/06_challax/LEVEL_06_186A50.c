/* RAC5 role
 * Symbol: func_186A50
 * Name: UpdateBeamWeapon
 * Kind: inferred
 * Subsystem: Weapons / Beam
 * Confidence: medium
 * Behavior: Updates a beam for one frame. It grows the beam length factor up
 *   to one and computes the end point. When the full beam hits level geometry
 *   it places a mark along the hit normal, and while the tick counter allows
 *   it throws a particle in a random direction near the end. Then it moves
 *   three line pieces and one glow to the new end points, gives one line a
 *   random width and the glow a random size and rotation.
 * Evidence: The four pieces at +0x94 to +0xA0 of the record receive the two
 *   end points and have their hidden byte cleared. func_0E4798 is the mark
 *   call and func_0D6B40 takes a position, a velocity and two colors. The
 *   weapon that owns the record and the meaning of hit kind 1 are not
 *   established.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x187F10
 */

/* LEVEL_06.REL:0x187F10 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct { u8 value; } Flag;
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    char pad00[0x05];
    u8 hidden;
    char pad06[0x0C - 0x06];
    Vec3 start;
    float start_width;
    char pad1C[0x20 - 0x1C];
    Vec3 end;
    float end_width;
} Line;

typedef struct {
    char pad00[0x04];
    u8 hidden;
    char pad05[0x0C - 0x05];
    Vec3 position;
    float size;
    float turn_sin;
    float turn_cos;
} Glow;

typedef struct {
    char pad00[0x5C];
    Vec3 start;
    char pad68[0x94 - 0x68];
    Line *lines[3];
    Glow *glow;
    char padA4[0xB0 - 0xA4];
    float length;
    Vec3 direction;
    char padC0[0xD0 - 0xC0];
    float growth;
    char padD4[4];
    u8 ticks;
} Beam;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x58 - 0x40];
    Beam *beam;
} Object;

typedef struct {
    Vec3 normal;
    char pad0C[0x14 - 0x0C];
    int kind;
} Hit;

extern Vec3 D_00206D08;
extern Vec3 D_00206D28;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern float fabsf(float);
extern void func_0E4798(int, Vec3 *, Vec3 *, float, u32, float, float, float, int, Vec3 *, int, int);
extern void func_0D6B40(int, Vec3 *, Vec3 *, u32, u32, float, float, float, float, float, float, int, int, int);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline u8 IsZero(float x)
{
    Flag zero;

    zero.value = fabsf(x) <= 1e-5f;
    return zero.value;
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static inline float SinFromCos(float angle, float c)
{
    float s = Sqrt(1.0f - c * c);

    return angle < 0.0f ? -s : s;
}

static inline void CosSin(float angle, float *c, float *s)
{
    float x = cosf(angle);
    float y = SinFromCos(angle, x);

    *c = x;
    *s = y;
}

static inline void RandomDirection(Vec3 *out)
{
    float angle;
    float c;
    float s;
    float r;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    CosSin(angle, &c, &s);
    r = Sqrt(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

static inline void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void Advance(Vec3 *v, const Vec4 *b, float s)
{
    v->x += b->x * s;
    v->y += b->y * s;
    v->z += b->z * s;
}

void func_186A50(Object *object, Hit *hit)
{
    Beam *beam = object->beam;
    Vec3 start;
    Vec3 end;
    Vec3 normal;
    Vec3 side;
    Vec3 mark;
    float size;
    Glow *glow;

    if (beam->growth < 1.0f)
        beam->growth += (0.10000000894069672f * STEP);
    Copy(&start, &beam->start);
    AddScaled(&end, &start, &beam->direction, beam->length * beam->growth);
    if (hit->kind == 1 && IsZero(beam->growth - 1.0f)) {
        Copy(&normal, &hit->normal);
        Cross(&side, &normal, &D_00206D08);
        if (fabsf(LengthSquared(&side)) > 0.01f)
            Copy(&side, &D_00206D08);
        else
            Copy(&side, &D_00206D28);
        AddScaled(&mark, &end, &hit->normal, 0.05f);
        func_0E4798(2, &mark, &normal, 0.1f, 0xFF111111, 0.75f, 0.5f, RandomRange(0.0f, 6.2831854820251465f), 0x22, &side, 3, 0);
    }
    if (beam->ticks & 7) {
        RandomDirection(&normal);
        Scale(&normal, 0.5f);
        Advance(&normal, &object->forward, -1.0f);
        func_0D6B40(2, &end, &normal, 0xFF2085E3, 0xFFFFFFFF, (0.10000000894069672f * STEP), 0.5f, 0.01f, (0.0005f * STEP * STEP), 0.1f, 1.0f, 0, 3, 0);
    }
    Copy(&beam->lines[0]->start, &start);
    Copy(&beam->lines[0]->end, &end);
    beam->lines[0]->hidden = 0;
    Copy(&beam->lines[1]->start, &start);
    Copy(&beam->lines[1]->end, &end);
    beam->lines[1]->hidden = 0;
    Copy(&beam->lines[2]->start, &start);
    Copy(&beam->lines[2]->end, &end);
    size = RandomRange(0.1f, 0.3f);
    beam->lines[2]->end_width = beam->lines[2]->start_width = size;
    beam->lines[2]->hidden = 0;
    glow = beam->glow;
    CosSin(RandomRange(-3.1415927410125732f, 3.1415927410125732f), &glow->turn_cos, &glow->turn_sin);
    beam->glow->size = RandomRange(0.1f, 0.5f);
    Copy(&beam->glow->position, &start);
    beam->glow->hidden = 0;
}
