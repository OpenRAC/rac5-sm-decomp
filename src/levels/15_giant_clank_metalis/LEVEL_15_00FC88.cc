/* RAC5 role
 * Symbol: func_00FC88
 * Name: SwingLimbAgainstSphere
 * Kind: descriptive
 * Subsystem: Collision / Swinging limb
 * Confidence: medium
 * Behavior: Tests one sphere against a tapered limb that swings from a
 *   pivot. It finds the first contact of the limb with the sphere, moves the
 *   pivot sideways within its limits when the limb would hit early, computes
 *   how far the end of the limb has to swing to clear the sphere, and stores
 *   the result when it is the closest contact so far.
 * Evidence: Called by LEVEL_01:0x00D090 for sphere shapes, next to the box
 *   test LEVEL_01:0x00F1E0 and the triangle test LEVEL_01:0x00D858, which
 *   write the same result block. It uses func_0DEAE0 (ray against sphere),
 *   func_00AF98 (two-bone joint solver) and func_00B2A8 (circle against
 *   plane).
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x00FC88, LEVEL_21.REL + 0x00FC88; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x00FC88 */
typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 up;
    VEC3 left;
    VEC3 at;
} MATRIX3;

typedef struct Sphere {
    VEC3 center;                /* 0x00 */
    float radius;               /* 0x0C */
} Sphere;

typedef struct Arm {
    VEC3 base;                  /* 0x00 */
    VEC3 anchor;                /* 0x0C */
    VEC3 origin;                /* 0x18 */
    float tip_radius;           /* 0x24 */
    float root_radius;          /* 0x28 */
    char pad_2C[0xC];
    float u;                    /* 0x38 */
    float v;                    /* 0x3C */
    VEC3 u_axis;                /* 0x40 */
    VEC3 v_axis;                /* 0x4C */
    float u_min;                /* 0x58 */
    float u_max;                /* 0x5C */
    float v_max;                /* 0x60 */
    VEC3 side;                  /* 0x64 */
} Arm;

typedef struct Sweep {
    MATRIX3 axes;               /* 0x00 */
    VEC3 pivot;                 /* 0x24 */
    char pad_30[0xC];
    float reach;                /* 0x3C */
    float unk_40;
    float unk_44;
    float unk_48;
    float length;               /* 0x4C */
    float inv_length;           /* 0x50 */
    float unk_54;
    float unk_58;
    char pad_5C[0x18];
    VEC3 offset;                /* 0x74 */
    VEC3 anchor;                /* 0x80 */
    char pad_8C[0x4];
    float u;                    /* 0x90 */
    float v;                    /* 0x94 */
    VEC3 far_anchor;            /* 0x98 */
    float far_dist2;            /* 0xA4 */
    float far_u;                /* 0xA8 */
    float far_v;                /* 0xAC */
    VEC3 away;                  /* 0xB0 */
    float best;                 /* 0xBC */
    float best_height;          /* 0xC0 */
} Sweep;

extern "C" {
extern VEC3 D_0016C5D8;
extern float sqrtf(float x);
extern void func_0EBEC0(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern int func_0DEAE0(float *out, const VEC3 *start, const VEC3 *direction, float limit,
    const VEC3 *center, float square);
extern int func_00B2A8(VEC3 *out, VEC3 *pivot, VEC3 *normal, VEC3 *axis, float along,
    float radius, float length);
extern void func_00AF98(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *p, float radius,
    const VEC3 *n, float length, const VEC3 *up);
void func_00FC88(Sweep *self, const Arm *arm, const Sphere *sphere);
}

static inline float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static inline void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float s)
{
    out->x = base->x + dir->x * s;
    out->y = base->y + dir->y * s;
    out->z = base->z + dir->z * s;
}

static inline float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(VEC3 *v)
{
    float inv;

    inv = 1.0f / sqrtf(Dot(v, v));
    Scale(v, v, inv);
}

static inline bool SafeNormalize(VEC3 *v)
{
    float len2;
    float inv;

    len2 = Dot(v, v);
    if (len2 < 2.3841858e-07f)
        return 0;
    inv = 1.0f / sqrtf(len2);
    Scale(v, v, inv);
    return 1;
}

static inline bool UnitCross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Cross(out, a, b);
    return SafeNormalize(out);
}

static inline int UnitCrossEither(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c)
{
    if (UnitCross(out, a, b))
        return 1;
    return UnitCross(out, a, c);
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline float RadiusAt(const Arm *arm, float t)
{
    return (arm->root_radius - arm->tip_radius) * t + arm->tip_radius;
}

static inline const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static inline void LookAlong(MATRIX3 *axes, const VEC3 *dir, float scale)
{
    Scale(&axes->at, dir, scale);
    func_0EBEC0(&axes->up, &axes->left, &axes->at);
}

static inline bool NearestPointInReach(VEC3 *out, const Sphere *sphere, float reach)
{
    float square = Dot(&sphere->center, &sphere->center);
    float limit = sphere->radius + reach;

    if (square > limit * limit || square <= sphere->radius * sphere->radius)
        return 0;
    Scale(out, &sphere->center, 1.0f - sphere->radius / sqrtf(square));
    return 1;
}

static inline void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *other)
{
    float square = Dot(v, v);

    if (square < 2.3841858e-07f) {
        out->x = other->x;
        out->y = other->y;
        out->z = other->z;
    } else {
        Scale(out, v, 1.0f / sqrtf(square));
    }
}

static inline bool ConeHit(float *err, VEC3 *point, VEC3 *normal, const Sphere *sphere,
    const MATRIX3 *axes, float length, float radius, float taper)
{
    VEC3 side;
    VEC3 out;
    float dist;
    float square = sphere->radius * sphere->radius;
    float x;
    float y;
    float gap;
    float dx;
    float dy;
    float slope;
    float scale;
    float along;
    float rest;

    if (func_0DEAE0(&dist, &D_0016C5D8, &axes->at, length, &sphere->center, square)) {
        *err = 0.0f;
        Scale(point, &axes->at, dist);
        return 1;
    }
    Cross(&side, &axes->at, &sphere->center);
    Cross(&out, &side, &axes->at);
    Normalize(&out);
    x = Dot(&out, &sphere->center);
    y = Dot(&axes->at, &sphere->center);
    slope = radius * taper;
    scale = slope * slope + 1.0f;
    gap = x - radius;
    along = slope * gap + y;
    if (along < 0.0f) {
        dx = -gap;
        dy = -y;
    } else if (length * scale < along) {
        dx = length * slope - gap;
        dy = length - y;
    } else {
        float t = along / scale;

        dx = slope * t - gap;
        dy = t - y;
    }
    rest = square - dy * dy;
    if (rest < dx * dx)
        return 0;
    {
        float reach = x - sqrtf(rest);

        *err = 1.0f;
        Scale(point, &out, reach);
    }
    AddScaled(point, point, &axes->at, y + dy);
    NormalizeOr(normal, point, &axes->at);
    return 1;
}

static inline float SwingRatio(float square, const Sweep *self, const Arm *arm, float height)
{
    float dist;

    if (square < 2.3841858e-07f)
        return 0.0f;
    dist = sqrtf(square);
    return dist / RadiusAt(arm, height * self->inv_length);
}

void func_00FC88(Sweep *self, const Arm *arm, const Sphere *sphere)
{
    VEC3 point;
    VEC3 hit;
    VEC3 away;
    VEC3 anchor;
    VEC3 pivot;
    VEC3 rel;
    VEC3 foot;
    float u;
    float v;
    float length;
    float height;

    if (NearestPointInReach(&point, sphere, arm->root_radius) && Dot(&point, &self->axes.at) <= 0.0f) {
        float square;

        pivot = self->pivot;
        anchor = arm->anchor;
        u = arm->u;
        v = arm->v;
        length = self->length;
        height = length;
        Sub(&rel, &point, &pivot);
        Sub(&away, &point, &D_0016C5D8);
        square = Dot(&away, &away);
        Cross(&foot, &rel, &away);
        if (square < 0.0001f || !SafeNormalize(&foot)) {
            if (!UnitCrossEither(&foot, &rel, &arm->side, &arm->u_axis))
                return;
        }
        {
            VEC3 pole;

            if (square < 0.0001f) {
                if (!UnitCross(&pole, &foot, &arm->side))
                    return;
            } else {
                float inv = 1.0f / sqrtf(square);

                Scale(&pole, &away, -inv);
            }
            if (!func_00B2A8(&hit, &pivot, &pole, &foot, Dot(&pole, &point), arm->root_radius, height))
                return;
        }
    } else {
        float t;
        float along;
        float radius;

        t = 0.0f;
        if (!ConeHit(&t, &point, &rel, sphere, &self->axes, self->length, self->unk_40, self->unk_58))
            return;
        along = Dot(&point, &self->axes.at);
        radius = Lerp(arm->root_radius, arm->tip_radius, along * self->inv_length);
        Scale(&foot, &self->axes.at, along);
        if (t > 1.0000001e-06f && along > arm->root_radius) {
            VEC3 side;
            VEC3 swung;
            VEC3 reach;
            VEC3 shift;
            MATRIX3 axes;
            float raw_u;
            float raw_v;
            float v_min;
            float moved;
            float inv;

            Sub(&away, &point, &foot);
            Cross(&side, &point, &away);
            Normalize(&side);
            func_00AF98(&swung, &D_0016C5D8, &foot, &point, radius, &side, along, &arm->side);
            Scale(&reach, &swung, self->length / along);
            Sub(&shift, &reach, &self->pivot);
            raw_u = arm->u + Dot(&shift, &arm->u_axis);
            u = *Clamp(&raw_u, &arm->u_min, &arm->u_max);
            raw_v = arm->v + Dot(&shift, &arm->v_axis);
            v_min = -arm->v_max;
            v = *Clamp(&raw_v, &v_min, &arm->v_max);
            AddScaled(&anchor, &arm->base, &arm->u_axis, u);
            AddScaled(&anchor, &anchor, &arm->v_axis, v);
            Sub(&pivot, &anchor, &arm->origin);
            moved = (u - arm->u) * (u - arm->u) + (v - arm->v) * (v - arm->v);
            if (moved > self->far_dist2) {
                self->far_dist2 = moved;
                self->far_anchor = anchor;
                self->far_u = u;
                self->far_v = v;
            }
            length = Length(&pivot);
            inv = 1.0f / length;
            LookAlong(&axes, &pivot, inv);
            if (!ConeHit(&t, &point, &rel, sphere, &axes, length, self->unk_40, inv * self->unk_48))
                return;
            along = Dot(&point, &axes.at);
            height = length - along;
            if (height < arm->tip_radius)
                return;
            Scale(&foot, &axes.at, along);
            radius = RadiusAt(arm, height * inv);
        } else {
            height = self->length - along;
            if (height < arm->tip_radius)
                return;
            pivot = self->pivot;
            length = self->length;
            u = arm->u;
            v = arm->v;
            anchor = arm->anchor;
        }
        {
            VEC3 dir;
            VEC3 axis;

            Sub(&away, &point, &foot);
            Sub(&dir, &point, &pivot);
            Cross(&axis, &dir, &away);
            if (Dot(&away, &away) < 0.0001f || !SafeNormalize(&axis)) {
                if (!UnitCrossEither(&axis, &dir, &arm->side, &arm->u_axis))
                    return;
            }
            func_00AF98(&hit, &pivot, &foot, &point, radius, &axis, height, &arm->side);
        }
    }
    {
        VEC3 end;
        VEC3 offset;
        float ratio;

        Sub(&rel, &hit, &pivot);
        Scale(&foot, &rel, length / height);
        Add(&end, &anchor, &foot);
        Sub(&offset, &end, &arm->origin);
        ratio = SwingRatio(Dot(&away, &away), self, arm, height);
        if (ratio < self->best || (ratio == 0.0f && height < self->best_height)) {
            self->best = ratio;
            self->best_height = height;
            self->offset = offset;
            self->away = away;
            self->anchor = anchor;
            self->u = u;
            self->v = v;
        }
    }
}
