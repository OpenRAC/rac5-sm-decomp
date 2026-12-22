/* RAC5 role
 * Symbol: func_217F78
 * Name: PlaceDecalByRay
 * Kind: descriptive
 * Subsystem: Effects / Decals
 * Confidence: high
 * Behavior: Casts a ray of length 10 from a point slightly in front of the
 *   given position, against the given direction. When it meets a surface of an
 *   allowed kind, it builds two axes on the surface, picks one half of the
 *   texture at random and submits one decal two hundredths in front of the
 *   hit. When the struck object can carry it, the decal is first moved into
 *   the space of that object.
 * Evidence: func_021658 is the ray query and fills the normal, object and
 *   kind; D_00261B18 and D_00261B08 are the reference axes, the second is used
 *   when the first is parallel to the normal; func_137D28 inverts the object
 *   matrix and func_137270 and func_136E98 apply it. func_223AE0 receives the
 *   finished record. What the two caller words select is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x217F78; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x217F78 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x3C];
    unsigned int flags_3C;
} Class;

typedef struct {
    char pad_00[0x10];
    Class *class_10;
    char pad_14[0x2B];
    unsigned char kind_3F;
} Info;

typedef struct {
    char pad_00[0x40];
    Info *info_40;
    char pad_44[0x20];
    unsigned int flags_64;
} Obj;

typedef struct {
    Vec3 normal_00;
    char pad_0C[4];
    Obj *obj_10;
    int kind_14;
} Hit;

typedef struct {
    float left;
    float top;
    float right;
    float bottom;
} Rect;

typedef struct {
    void *params_00;
    void *colors_04;
    Vec3 *pos_08;
    Vec3 *cross_0C;
    Vec3 *face_10;
    Obj *obj_14;
    Rect uv_18;
} Query;

typedef struct {
    unsigned char on;
} Flag;

extern Vec3 D_00261B18;
extern Vec3 D_00261B08;

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_021658(float distance, float *output, Hit *contact, const float *origin, const float *direction,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern void func_137D28(float *m, Obj *obj, int flags);
extern void func_137270(Vec3 *out, float *m, Vec3 *v);
extern void func_136E98(Vec3 *out, float *m, Vec3 *v);
extern void func_223AE0(void *ctx, Query *q, int count, float a, float b);

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Neg(Vec3 *d, const Vec3 *a)
{
    d->x = -a->x;
    d->y = -a->y;
    d->z = -a->z;
}

static inline void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline unsigned char IsZero(const Vec3 *v)
{
    Flag zero;

    zero.on = fabsf(LengthSquared(v)) <= 0.00001f;
    return zero.on;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec3 *v)
{
    float length = LengthSquared(v);
    float scale;

    if (length < 2.3841858e-07f)
        return;
    length = Sqrt(length);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline unsigned char ModelKind(const Obj *o)
{
    return o->info_40->kind_3F;
}

static inline unsigned int ClassFlags(Obj *o)
{
    return o->info_40->class_10->flags_3C;
}

static inline int IsHidden(Obj *o)
{
    return !(o->flags_64 & 1);
}

static inline unsigned char IsBusy(Obj *o)
{
    Flag busy;

    busy.on = 0;
    if ((o->flags_64 & 0x2E) || IsHidden(o)) {
        busy.on = 1;
    }
    return busy.on;
}

static inline unsigned char IsFree(Obj *o, unsigned int flags)
{
    Flag ok;

    ok.on = 0;
    if (!IsBusy(o) && !(flags & 0x22)) {
        ok.on = 1;
    }
    return ok.on;
}

void func_217F78(void *ctx, Vec3 *pos, Vec3 *dir, void *params, void *colors)
{
    Hit hit;
    Vec3 from;
    Vec3 ray;
    Vec3 place;
    Vec3 face;
    Vec3 cross;
    Query q;
    float m[12];
    float distance = 50.0f;

    AddScaled(&from, pos, dir, 0.3f);
    Neg(&ray, dir);
    hit.kind_14 = 0;
    if (!func_021658(10.0f, &distance, &hit, &from.x, &ray.x, 0x28, 0, 0))
        return;
    if (hit.kind_14 == 0)
        return;
    if (hit.kind_14 == 2 && ModelKind(hit.obj_10) != 5 && ModelKind(hit.obj_10) != 4 && ModelKind(hit.obj_10) != 6)
        return;
    Cross(&face, &D_00261B18, &hit.normal_00);
    AddScaled(&place, &from, &ray, distance - 0.02f);
    if (IsZero(&face))
        Cross(&face, &D_00261B08, &hit.normal_00);
    Normalize(&face);
    Cross(&cross, &hit.normal_00, &face);
    q.params_00 = params;
    q.colors_04 = colors;
    q.pos_08 = &place;
    q.cross_0C = &cross;
    q.face_10 = &face;
    q.uv_18.left = 0.0f;
    q.uv_18.right = 32768.0f;
    if (rand() >> 30) {
        q.uv_18.top = 0.0f;
        q.uv_18.bottom = 16384.0f;
    } else {
        q.uv_18.top = 16384.0f;
        q.uv_18.bottom = 32768.0f;
    }
    if (hit.kind_14 == 2 && (ClassFlags(hit.obj_10) & 0x10) && IsFree(hit.obj_10, ClassFlags(hit.obj_10))) {
        func_137D28(m, hit.obj_10, 0);
        func_137270(&place, m, &place);
        func_136E98(&cross, m, &cross);
        func_136E98(&face, m, &face);
        q.obj_14 = hit.obj_10;
    } else {
        q.obj_14 = 0;
    }
    func_223AE0(ctx, &q, 1, 0.0f, 0.0f);
}
