/* RAC5 role
 * Symbol: func_06D420
 * Name: InitStripDescription
 * Kind: descriptive
 * Subsystem: Effects / Strips
 * Confidence: high
 * Behavior: Fills the description of a strip drawn around an axis. It copies
 *   the origin, normalizes the axis and builds two perpendicular directions
 *   from it and a reference vector. It then stores the first style (a half
 *   width, a scale and a white color with the given alpha) and five unit
 *   directions spaced evenly around the axis.
 * Evidence: Five directions are the sine and cosine of i / 5 of a full turn
 *   applied to tangent and bitangent, alpha is multiplied by 15 and placed
 *   above 0xFFF in rgba, and the reference vector is D_00217E88. The meaning
 *   of y and scale in the style is inferred from their position only.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x06D420; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x06D420 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned short rgba;
    unsigned short reserved;
    float y;
    float scale;
} StripStyle;

typedef struct {
    Vec3 origin;
    Vec3 tangent;
    Vec3 bitangent;
    Vec3 directions[5];
    StripStyle styles[1];
} StripInput;

extern Vec3 D_00217E88;
extern float sqrtf(float x);
extern float sinf(float x);
extern float cosf(float x);

static __inline__ void SetVec(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float LengthSq(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(Vec3 *out, float s, Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

static __inline__ void NormalizeSafe(Vec3 *v)
{
    float lengthSq = LengthSq(v);

    if (!(lengthSq < 2.384185791015625e-07f)) {
        float s = 1.0f / sqrtf(lengthSq);

        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
}

void func_06D420(StripInput *out, Vec3 *origin, Vec3 *axis, float y, float scale, float alpha)
{
    Vec3 unit;
    unsigned int i;

    SetVec(&out->origin, origin);
    Scale(&unit, 1.0f / sqrtf(LengthSq(axis)), axis);
    Cross(&out->bitangent, &D_00217E88, &unit);
    NormalizeSafe(&out->bitangent);
    Cross(&out->tangent, &unit, &out->bitangent);
    out->styles[0].scale = scale;
    out->styles[0].y = y;
    out->styles[0].rgba = ((int)(alpha * 15.0f) << 12) | 0xFFF;
    for (i = 0; i < 5; i++) {
        float angle = i / 5.0f * 6.2831855f;

        Scale(&out->directions[i], sinf(angle), &out->tangent);
        AddScaled(&out->directions[i], &out->bitangent, cosf(angle));
    }
}
