/* RAC5 role
 * Symbol: func_1E8188
 * Name: PlaceRandomSurfaceMark
 * Kind: descriptive
 * Subsystem: Effects / Surface marks
 * Confidence: medium
 * Behavior: Places one mark at a position on the surface of a hit record. It
 *   builds two unit axes in the plane of the surface from a random horizontal
 *   direction and the surface normal, and picks one of the four quarters of
 *   the texture at random. When the hit is an object of a class with the flag
 *   0x10 that is in use and has none of the blocking flags, the position and
 *   the axes are transformed into the space of the object and the mark is
 *   attached to it.
 * Evidence: func_1E7C90 fills particle records from the same record in the
 *   accepted LEVEL_01:0x1D6C20. func_124858 inverts the matrix of the object,
 *   func_123ED0 transforms a point and func_123AF8 a direction. D_00212898 and
 *   D_002128B8 hold the sizes, life times and colors. Which weapon or effect
 *   uses the mark is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1E8188; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1E8188 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x3C];
    unsigned int flags;
} Class;

typedef struct {
    char pad_00[0x10];
    Class *klass;
    char pad_14[0x2B];
    unsigned char kind;
} Info;

typedef struct {
    char pad_00[0x40];
    Info *info;
    char pad_44[0x20];
    unsigned int flags;
} Obj;

typedef struct {
    Vec3 normal;
    char pad_0C[4];
    Obj *obj;
    int kind;
} Hit;

typedef struct {
    float left;
    float top;
    float right;
    float bottom;
} Rect;

typedef struct {
    void *params;
    void *colors;
    Vec3 *pos;
    Vec3 *cross;
    Vec3 *face;
    Obj *obj;
    Rect uv;
} Query;

typedef struct {
    unsigned char on;
} Flag;

extern int D_00212898[];
extern int D_002128B8[];

extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern void func_124858(float *m, Obj *obj, int flags);
extern void func_123ED0(Vec3 *out, float *m, Vec3 *v);
extern void func_123AF8(Vec3 *out, float *m, Vec3 *v);
extern void func_1E7C90(void *ctx, Query *q, int count, float a, float b);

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

static inline unsigned int ClassFlags(Obj *o)
{
    return o->info->klass->flags;
}

static inline unsigned char IsHidden(Obj *o)
{
    return !(o->flags & 1);
}

static inline unsigned char IsBusy(Obj *o)
{
    Flag busy;

    busy.on = 0;
    if ((o->flags & 0x2E) || IsHidden(o)) {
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

static inline float RandomUnit(void)
{
    return rand() * 4.6566129e-10f;
}

static inline float RandomAngle(void)
{
    float angle = RandomUnit();

    angle *= 2.0f;
    angle *= 3.1415927f;
    return angle;
}

static inline void SetCircle(Vec3 *v, float angle)
{
    v->x = cosf(angle);
    v->z = sinf(angle);
    v->y = 0.0f;
}

static inline void PickHalf(float *low, float *high)
{
    if (rand() >> 30) {
        *low = 0.0f;
        *high = 16384.0f;
    } else {
        *low = 16384.0f;
        *high = 32768.0f;
    }
}

static inline void Copy(Vec3 *d, const Vec3 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

void func_1E8188(void *ctx, const Vec3 *pos, const Hit *hit)
{
    Vec3 place;
    Vec3 face;
    Vec3 cross;
    Vec3 dir;
    Query q;
    float m[12];

    Copy(&place, pos);
    SetCircle(&dir, RandomAngle());
    Cross(&face, &dir, &hit->normal);
    Normalize(&face);
    Cross(&cross, &hit->normal, &face);
    q.params = D_00212898;
    q.colors = D_002128B8;
    q.pos = &place;
    q.cross = &cross;
    q.face = &face;
    PickHalf(&q.uv.left, &q.uv.right);
    PickHalf(&q.uv.top, &q.uv.bottom);
    if (hit->kind == 2 && (ClassFlags(hit->obj) & 0x10) && IsFree(hit->obj, ClassFlags(hit->obj))) {
        func_124858(m, hit->obj, 0);
        func_123ED0(&place, m, &place);
        func_123AF8(&cross, m, &cross);
        func_123AF8(&face, m, &face);
        q.obj = hit->obj;
    } else {
        q.obj = 0;
    }
    func_1E7C90(ctx, &q, 1, 0.0f, 0.0f);
}
