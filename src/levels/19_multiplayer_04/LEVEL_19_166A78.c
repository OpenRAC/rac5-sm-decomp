/* RAC5 role
 * Symbol: func_166A78
 * Name: RebuildBasisWithClampedPitch
 * Kind: descriptive
 * Subsystem: Actor movement / Orientation
 * Confidence: high
 * Behavior: Rebuilds the direction and up vectors of the object's basis. The
 *   pitch is the value from func_163EE8 plus 0.05, limited to the range -0.6
 *   to 0.4. The horizontal part of the target's direction is scaled to 1 minus
 *   the size of the pitch, the pitch becomes the vertical part, and the result
 *   is normalised into the direction. The up vector is the normalised cross
 *   product of the direction and the right vector.
 * Evidence: The accepted caller at LEVEL_17:0x15E3C8 first fills the record
 *   from the same target and then calls this function on it. The constants,
 *   the cross product and the two normalisations are read directly from the
 *   arithmetic.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x166A78; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x166A78 */
extern float sqrtf(float x);
extern float fabsf(float x);

typedef struct { float x, y, z; } Vec3;

typedef struct {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 dir;
    float w2;
} Src;

typedef struct {
    Src *src;
} Info;

typedef struct {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 dir;
    char pad2C[0x28];
    Info *info;
} Obj;

extern float func_163EE8(Src *s);

static __inline__ float *ClampP(float *v, float *lo, float *hi)
{
    if (*v < *lo) {
        return lo;
    }
    if (*hi < *v) {
        return hi;
    }
    return v;
}

static __inline__ float Len2(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void SetLenXZ(Vec3 *v, float len)
{
    float l;

    l = v->x * v->x + v->z * v->z;
    if (l < 2.3841858e-07f) {
        return;
    }
    l = len / sqrtf(l);
    v->x = l * v->x;
    v->z = l * v->z;
}

static __inline__ void ScaleTo(Vec3 *d, Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Cross(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Norm(Vec3 *v)
{
    float l;

    l = Len2(v);
    if (l < 2.3841858e-07f) {
        return;
    }
    Scale(v, 1.0f / sqrtf(l));
}

static __inline__ void NormTo(Vec3 *d, Vec3 *a)
{
    ScaleTo(d, a, 1.0f / sqrtf(Len2(a)));
}

void func_166A78(Obj *o)
{
    Info *info = o->info;
    Vec3 *dir;
    Vec3 v;
    float p;
    float lo;
    float hi;

    p = func_163EE8(info->src) + 0.05f;
    lo = -0.6f;
    hi = 0.4f;
    p = *ClampP(&p, &lo, &hi);
    dir = &info->src->dir;
    v.x = dir->x;
    v.z = dir->z;
    SetLenXZ(&v, 1.0f - fabsf(p));
    v.y = p;
    NormTo(&o->dir, &v);
    Cross(&o->up, &o->dir, &o->right);
    Norm(&o->up);
}
