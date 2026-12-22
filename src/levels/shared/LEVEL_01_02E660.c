/* RAC5 role
 * Symbol: func_02E660
 * Name: ResolveRollingContact
 * Kind: inferred
 * Subsystem: Physics / Rolling bodies
 * Confidence: medium
 * Behavior: Applies one contact to a moving body that spins about an axis.
 *   The speed is split into the part along the contact normal and the part
 *   across it. The part across is mixed with the speed that the spin gives at
 *   the radius, both parts are damped with their own factors and the speed is
 *   rebuilt. The new spin axis is perpendicular to the normal and the speed,
 *   and the spin per frame, limited to 135 degrees, is stored as sine and
 *   cosine. When there is no speed across the normal, the old spin fades
 *   towards zero instead.
 * Evidence: atan2f turns the stored sine and cosine into an angle that is
 *   multiplied by the third argument, and the new angle is the speed across
 *   the normal divided by the same argument, so that argument acts as a
 *   radius. The four factors come from a parameter record. The callers and the
 *   original name are not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x02E660, LEVEL_02.REL + 0x02EE20,
 *   LEVEL_03.REL + 0x02E450 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x02E660 */
typedef struct Params {
    char pad0[8];
    float f08;
    float f0C;
    float f10;
    float f14;
} Params;

typedef struct Obj {
    char pad0[4];
    float u[3];
    float w[3];
    float s;
    float c;
    char pad24[4];
    float d[3];
} Obj;

extern float sqrtf(float);
extern float fabsf(float);
extern float atan2f(float, float);
extern float cosf(float);

static inline float Dot(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static inline void Cross(float *r, float *a, float *b)
{
    r[0] = a[1] * b[2] - a[2] * b[1];
    r[1] = a[2] * b[0] - a[0] * b[2];
    r[2] = a[0] * b[1] - a[1] * b[0];
}

static inline void Perp(float *r, float *v, float *n, float s)
{
    r[0] = v[0] - n[0] * s;
    r[1] = v[1] - n[1] * s;
    r[2] = v[2] - n[2] * s;
}

static inline void Mix(float *r, float *v, float k, float *n, float m)
{
    r[0] = v[0] * k + n[0] * m;
    r[1] = v[1] * k + n[1] * m;
    r[2] = v[2] * k + n[2] * m;
}

static inline void Scale(float *r, float *v, float k)
{
    r[0] = v[0] * k;
    r[1] = v[1] * k;
    r[2] = v[2] * k;
}

static inline unsigned char Norm(float *dst, float *src)
{
    float len2 = Dot(src, src);
    float inv;

    if (len2 < 2.384185791015625e-07f)
        return 0;
    inv = 1.0f / sqrtf(len2);
    dst[0] = inv * src[0];
    dst[1] = inv * src[1];
    dst[2] = inv * src[2];
    return 1;
}

static inline float Length(float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

static inline float ClampBoth(float x, float limit)
{
    float y = x - limit + fabsf(x + limit);

    return (y + 2.0f * limit - fabsf(2.0f * limit - y)) * 0.25f;
}

void func_02E660(Obj *o, Params *p, float t)
{
    float a[3];
    float b[3];
    float cc[3];
    float dot, dot2;

    dot = Dot(o->u, o->d);
    Perp(a, o->u, o->d, dot);
    Cross(b, o->w, o->d);
    if (Norm(b, b)) {
        float m = atan2f(o->s, o->c) * t;
        Mix(a, a, 1.0f - p->f10, b, m * p->f10);
    }
    dot2 = dot * p->f0C;
    Scale(a, a, p->f08);
    Perp(o->u, a, o->d, dot2);
    Cross(cc, o->d, a);
    if (Norm(o->w, cc)) {
        float len;
        float x;
        float ang, cs, sn, s2;

        len = Length(a);
        x = p->f08 * len / t;
        ang = ClampBoth(x, 2.356194496154785f);
        cs = cosf(ang);
        s2 = 1.0f - cs * cs;
        sn = sqrtf(s2);
        if (ang < 0.0f)
            sn = -sn;
        o->s = sn;
        o->c = cs;
    } else {
        float k = p->f14;
        float cs, sn, len2, inv;

        cs = o->c * k + (1.0f - k);
        sn = o->s * k;
        len2 = cs * cs + sn * sn;
        inv = 1.0f / sqrtf(len2);
        o->c = cs * inv;
        o->s = sn * inv;
    }
}
