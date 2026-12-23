/* RAC5 role
 * Symbol: func_19C688
 * Name: BuildBasisFromAttachedModel
 * Kind: descriptive
 * Subsystem: Moby / Transform
 * Confidence: medium
 * Behavior: Builds a transform for an object that faces against its stored
 *   facing vector in the ground plane and gives it to a model. It then
 *   transforms two fixed points with that transform and writes the output
 *   basis of the object: the forward axis runs from the first point to the
 *   second, the other two axes are perpendicular to it, and the origin is the
 *   first point.
 * Evidence: func_123FF0 and func_123D68 transform the constant points
 *   D_0022E100, D_0022E110 and D_0022E120, and func_04A5B0 receives the model
 *   record D_0023E540 with the transform. func_03ACA0 is called with the
 *   constant 43, whose meaning is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19C688; one complete USA placement
 */

/* LEVEL_10.REL:0x19C688 */
extern "C" {
struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    union {
        float m[4][4];
        struct {
            Vec4 right;
            Vec4 up;
            Vec4 forward;
            Vec4 pos;
        };
    };
};

typedef struct {
    char pad00[0x20];
    Vec4 facing;
    char pad30[0x28];
    Matrix *basis;
} Obj;

extern float sqrtf(float x);
extern void func_123FF0(Vec4 *out, Obj *o, Vec4 *offset);
extern void func_04A5B0(void *model, Matrix *m);
extern void func_03ACA0(int id);
extern void func_123D68(Vec3 *out, Matrix *m, Vec3 *v);
extern Vec4 D_0022E100;
extern Vec4 D_0022E110;
extern Vec4 D_0022E120;
extern int D_0023E540[];

static __inline__ void Normalize(Vec4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.3841858e-7f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Subtract(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Cross(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void CopyVec3(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_19C688(Obj *o)
{
    Matrix *basis = o->basis;
    Matrix local = { { {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { -o->facing.x, 0.0f, -o->facing.z, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    } } };

    Normalize(&local.forward);
    Cross(&local.right, &local.up, &local.forward);
    func_123FF0(&local.pos, o, &D_0022E100);
    func_04A5B0(D_0023E540, &local);
    func_03ACA0(0x2B);

    Vec4 from;
    Vec4 to;

    func_123D68((Vec3 *)&from, &local, (Vec3 *)&D_0022E110);
    func_123D68((Vec3 *)&to, &local, (Vec3 *)&D_0022E120);
    Subtract(&basis->forward, &to, &from);
    Normalize(&basis->forward);
    Cross(&basis->right, &local.up, &basis->forward);
    Normalize(&basis->right);
    Cross(&basis->up, &basis->forward, &basis->right);
    CopyVec3(&basis->pos, &from);
}
}
