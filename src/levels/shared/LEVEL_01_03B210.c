/* Project the direction off the axis and update the object's vectors. */
extern float sqrtf(float);

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x10];
    Vec3 axis;
    char pad1c[0x200 - 0x1c];
    Vec4 a;
    Vec4 b;
    Vec4 c;
} Obj;

extern Vec4 D_00217E78;

static __inline__ float Dot3(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Reject(Vec3 *out, Vec3 *v, Vec3 *n)
{
    float t = Dot3(v, n);
    out->x = v->x - n->x * t;
    out->y = v->y - n->y * t;
    out->z = v->z - n->z * t;
}

static __inline__ void NormalizeTo(Vec4 *out, Vec3 *v)
{
    float len2 = Dot3(v, v);
    float inv;

    if (len2 < 2.384185791015625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

void func_03B210(Obj *o, Vec3 *v)
{
    Vec3 d;

    Reject(&d, v, &o->axis);
    NormalizeTo(&o->a, &d);
    o->b = o->a;
    o->c = D_00217E78;
}
