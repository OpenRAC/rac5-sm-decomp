/* RAC5 role
 * Symbol: func_05F3D8
 * Name: ApplySlopeDrift
 * Kind: descriptive
 * Subsystem: Physics / Ground
 * Confidence: medium
 * Behavior: Moves an object down a tilted surface. It returns at once when
 *   the object is missing or when the global ground normal is nearly equal to
 *   the reference vector; otherwise it computes the downward direction in the
 *   plane of the ground, moves the position by up to 0.2 units depending on
 *   the tilt, stores a clamped tilt value in the ground record, and turns the
 *   two direction vectors at 0x200 and 0x210 a little towards the slope before
 *   normalizing them. Returns nothing.
 * Evidence: D_002206F8 is used as a unit normal and D_00201A88 as the up
 *   vector of two cross products; the clamp ranges are 0.45 to 0.55 for the
 *   movement, 0.4 to 0.5 for the drift and 0.4 down to 0.3 for the stored
 *   value at 0x128. The object type and the meaning of the two directions are
 *   not established.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x05F558
 */

/* LEVEL_09.REL:0x05F558 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x1C4];
    Vec3 forward;
    float pad20C;
    Vec3 heading;
    char pad21C[0x20];
    float damping;
} Obj;

typedef struct {
    Vec3 normal;
    char pad0C[0x11C];
    float steep;
} Ground;

extern Ground D_002206F8;
extern Vec3 D_00201A88;

extern float sqrtf(float x);
extern float fabsf(float x);

static inline int ToBool(unsigned char value)
{
    return value;
}

static inline int IsNear(float a, float b)
{
    return ToBool(fabsf(a - b) <= 0.01f);
}

static inline int IsSame(const Vec3 *a, const Vec3 *b)
{
    return ToBool(IsNear(a->x, b->x) && IsNear(a->y, b->y) && IsNear(a->z, b->z));
}

static inline void Cross(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float length = Sqrt(square);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static inline void Negate(Vec3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static inline void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline const float *ClampRef(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

void func_05F3D8(Obj *o)
{
    Vec3 side;
    Vec3 slope;
    Vec3 forward;
    Vec3 heading;
    float move;
    float turn;

    if (o == 0)
        return;
    if (IsSame(&D_002206F8.normal, &D_00201A88))
        return;
    Cross(&side, &D_002206F8.normal, &D_00201A88);
    Cross(&slope, &side, &D_002206F8.normal);
    Normalize(&slope);
    if (slope.y > 0.0f)
        Negate(&slope);
    {
        float value = (fabsf(slope.y) - 0.45f) / (0.55f - 0.45f), low = 0.0f, high = 1.0f;

        move = *ClampRef(&value, &low, &high);
    }
    {
        float value = (fabsf(slope.y) - 0.4f) / (0.5f - 0.4f), low = 0.0f, high = 1.0f;

        turn = *ClampRef(&value, &low, &high);
    }
    {
        float value = (0.4f - fabsf(slope.y)) / (0.4f - 0.3f), low = 0.0f, high = 1.0f;

        D_002206F8.steep = *ClampRef(&value, &low, &high);
    }
    AddScaled(&o->pos, &o->pos, &slope, move * 0.24f);
    Scale(&slope, turn * (0.020000001415610313f * STEP * STEP));
    AddScaled(&forward, &slope, &o->forward, o->damping);
    AddScaled(&heading, &slope, &o->heading, o->damping);
    Copy(&o->forward, &forward);
    Copy(&o->heading, &heading);
    Normalize(&o->forward);
    Normalize(&o->heading);
}
