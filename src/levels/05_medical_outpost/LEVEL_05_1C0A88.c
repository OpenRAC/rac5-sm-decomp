/* RAC5 role
 * Symbol: func_1C0A88
 * Name: PlaceEffectOnContact
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: Builds the position, facing and cross axis of an effect from an
 *   object's transform, 0.1 units along its reversed right or up axis, and
 *   submits them with two parameter blocks to an effect owner. When the
 *   contact names an object that is visible, idle and allowed by its class
 *   flags, the three vectors are moved into that object's space and the object
 *   is attached.
 * Evidence: The matrix helper 0x126A00 inverts the contact object's
 *   transform and the position and the two axes are run through the 4x3 and
 *   3x3 vector multiplies. The two parameter blocks are fixed data records
 *   passed by the callers at 0x1D1C40 and 0x1D40F0. What the effect owner
 *   draws is not established here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1C0A88; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1C0A88 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[4][3];
} Matrix43;

typedef struct {
    char pad_00[0x3C];
    unsigned int flags_3C;
} Class;

typedef struct {
    char pad_00[0x10];
    Class *class_10;
} Info;

typedef struct {
    Vec3 right_00;
    char pad_0C[4];
    Vec3 up_10;
    char pad_1C[4];
    Vec3 dir_20;
    char pad_2C[4];
    Vec3 pos_30;
    char pad_3C[4];
    Info *info_40;
    char pad_44[0x20];
    unsigned int flags_64;
} Obj;

typedef struct {
    Vec3 axis_00;
    char pad_0C[4];
    Obj *obj_10;
    int kind_14;
} Link;

typedef struct {
    void *params_00;
    void *colors_04;
    Vec3 *pos_08;
    Vec3 *cross_0C;
    Vec3 *face_10;
    Obj *obj_14;
} Query;

typedef struct {
    unsigned char on;
} Flag;

extern void func_1223E8(float *m, Obj *obj, int flags);
extern void func_121A88(Vec3 *out, float *m, Vec3 *v);
extern void func_1216B0(Vec3 *out, float *m, Vec3 *v);
extern void func_1CF2B8(void *ctx, Query *q, int count, float a, float b);

static __inline__ void Copy(Vec3 *d, Vec3 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ void Negate(Vec3 *d)
{
    d->x = -d->x;
    d->y = -d->y;
    d->z = -d->z;
}

static __inline__ void Neg(Vec3 *d, Vec3 *a)
{
    d->x = -a->x;
    d->y = -a->y;
    d->z = -a->z;
}

static __inline__ void Cross(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, float k)
{
    d->x += a->x * k;
    d->y += a->y * k;
    d->z += a->z * k;
}

static __inline__ unsigned int ClassFlags(Obj *o)
{
    return o->info_40->class_10->flags_3C;
}

static __inline__ int IsHidden(Obj *o)
{
    return !(o->flags_64 & 1);
}

static __inline__ unsigned char IsBusy(Obj *o)
{
    Flag busy;

    busy.on = 0;
    if ((o->flags_64 & 0x2E) || IsHidden(o)) {
        busy.on = 1;
    }
    return busy.on;
}

static __inline__ unsigned char IsFree(Obj *o, unsigned int flags)
{
    Flag ok;

    ok.on = 0;
    if (!IsBusy(o) && !(flags & 0x22)) {
        ok.on = 1;
    }
    return ok.on;
}

void func_1C0A88(void *ctx, Obj *a, Link *link, void *params, void *colors, int flip)
{
    Vec3 pos;
    Vec3 face;
    Vec3 cross;
    Query q;
    Matrix43 m;

    Copy(&pos, &a->pos_30);
    if (flip) {
        Copy(&face, &a->up_10);
        Negate(&face);
        Cross(&cross, &link->axis_00, &face);
    } else {
        Neg(&face, &a->right_00);
        Cross(&cross, &link->axis_00, &face);
    }
    AddScaled(&pos, &a->dir_20, 0.0f);
    AddScaled(&pos, &face, 0.1f);
    if (link->kind_14 == 2 && (ClassFlags(link->obj_10) & 0x10) && IsFree(link->obj_10, ClassFlags(link->obj_10))) {
        func_1223E8((float *)&m, link->obj_10, 0);
        func_121A88(&pos, (float *)&m, &pos);
        func_1216B0(&cross, (float *)&m, &cross);
        func_1216B0(&face, (float *)&m, &face);
        q.obj_14 = link->obj_10;
    } else {
        q.obj_14 = 0;
    }
    q.params_00 = params;
    q.colors_04 = colors;
    q.pos_08 = &pos;
    q.cross_0C = &cross;
    q.face_10 = &face;
    func_1CF2B8(ctx, &q, 1, 0.0f, 0.0f);
}
