/* RAC5 role
 * Symbol: func_1505F0
 * Name: BounceOffSurface
 * Kind: descriptive
 * Subsystem: Physics / Loose objects
 * Confidence: high
 * Behavior: Reflects the part of a body's velocity that points into a
 *   contact normal, keeps 95 percent of the rest, turns up to 80 percent of
 *   the speed into a random sideways kick and changes the spin around the new
 *   side axis. Returns 0 when the body is moving away from the surface and 1
 *   otherwise; on a floor with little speed left it returns 1 without changing
 *   anything.
 * Evidence: The velocity is at offset 8 of the record at body + 0x58, the
 *   axis at 0x14 and the spin rate at 0x20, and the accepted caller 0x150AC8
 *   passes the result of a sweep test as the contact. The factor
 *   4.656612873077393e-10 converts rand to 0..1.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1505F0, LEVEL_17.REL + 0x1496C8,
 *   LEVEL_18.REL + 0x14ED68 and 1 more placements of this source; 4 complete
 *   USA placements share this behavior
 */

/* LEVEL_16.REL:0x1505F0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[8];
    Vec3 vel_08;
    Vec3 axis_14;
    float spin_20;
} Motion;

typedef struct {
    char pad_00[0x58];
    Motion *motion_58;
} Body;

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, float k)
{
    d->x += a->x * k;
    d->y += a->y * k;
    d->z += a->z * k;
}

static __inline__ void Scale(Vec3 *d, float k)
{
    d->x *= k;
    d->y *= k;
    d->z *= k;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Cross(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float span = hi - lo;

    return Random() * span + lo;
}

static __inline__ float LengthSquaredXZ(Vec3 *v)
{
    return v->x * v->x + v->z * v->z;
}

static __inline__ float LengthSquared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

int func_1505F0(Body *body, Vec3 *from, Vec3 *to, Vec3 *normal)
{
    Motion *m = body->motion_58;
    Vec3 side;
    float speed;
    float length;
    float r;
    float len2;
    float sideLength;

    speed = -Dot(normal, &m->vel_08);
    if (speed < 0.0f) {
        return 0;
    }
    if (normal->y >= 0.7f && m->vel_08.y < 0.0f && (m->vel_08.y >= -0.040000003f || speed * 0.5f <= 0.040000003f)) {
        if (LengthSquaredXZ(&m->vel_08) < 0.16000001f) {
            return 1;
        }
    }
    AddScaled(&m->vel_08, normal, speed);
    Scale(&m->vel_08, 0.95f);
    Cross(&side, normal, &m->vel_08);
    length = Length(&m->vel_08);
    len2 = LengthSquared(&side);
    if (len2 > 9.9999994e-11f) {
        sideLength = sqrtf(len2);
        Scale(&side, 1.0f / sideLength);
        r = RandomRange(-0.8f, 0.8f);
        Scale(&m->vel_08, 1.0f - fabsf(r));
        AddScaled(&m->vel_08, &side, length * r);
        if (length <= 0.01f || fabsf(m->spin_20) >= 0.62831855f) {
            m->spin_20 *= 0.3f;
        } else {
            m->spin_20 *= RandomRange(0.3f, 1.7f);
        }
        if (Random() < 0.3f) {
            m->spin_20 = -m->spin_20;
        }
        Copy(&m->axis_14, &side);
    } else {
        m->spin_20 = 0.0f;
    }
    AddScaled(&m->vel_08, normal, speed * 0.5f);
    return 1;
}
