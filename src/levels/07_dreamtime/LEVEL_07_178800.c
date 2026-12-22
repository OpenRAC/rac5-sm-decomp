/* RAC5 role
 * Symbol: func_178800
 * Name: UpdateExplodeBerry
 * Kind: descriptive
 * Subsystem: Explosive berry / Update
 * Confidence: high
 * Behavior: Per-frame update of an ExplodeBerry in flight. Turns the object
 *   by 30 degrees around its spin axis, applies gravity and moves it. The
 *   object explodes through func_178DA0 when it is more than 20 units below
 *   its start height, within 0.475 units of its target in the ground plane, or
 *   when a sphere of radius 0.475 at its position hits something, in which
 *   case it is moved to the hit point first. Otherwise the collision node is
 *   refreshed with the current bounds.
 * Evidence: The class callback table names ExplodeBerry::update. func_127410
 *   builds a rotation from axis and angle, func_1289F8 is the accepted
 *   VEC_MultiplyMatrix4By3, and flag 8 of the node and of the target is set
 *   during func_01FFD8 so that the sweep skips them.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x178800; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x178800 */
typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float m[12];
} Matrix3;

typedef struct Node {
    struct Node *next;
    char pad_04[8];
    unsigned short flags;
    unsigned char kind;
    unsigned char pool;
    Obj *owner;
    struct Node *prev;
} Node;

typedef struct {
    char pad_00[0xC];
    int solid;
    int mask1;
    int mask2;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char mode;
} Model;

typedef struct {
    Vec3 velocity;
    float startHeight;
    Vec3 axis;
    Obj *target;
} Flight;

struct Obj {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    Model *model;
    unsigned char modelIndex;
    char pad_45[0xF];
    Flight *flight;
    Node *node;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad[0x68];
} Pool;

extern Pool D_00244FF8[];

extern void func_127410(Matrix3 *out, Vec3 *axis, float angle);
extern void func_1289F8(Obj *out, Obj *in, Matrix3 *m);
extern void func_178DA0(Obj *o);
extern int func_083F28(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_0973F8(Pool *pool, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);
extern void func_179A08(Obj *o, int mask, int bits);
extern float func_01FFD8(Vec4 *hit, char *info, Vec4 *sphere, float radius, int mask, int a, int b);

static inline void AddTo(Vec3 *a, Vec3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline float SqrDistance2D(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static inline int IsLarge(Vec4 *lo, Vec4 *hi)
{
    float dx = hi->x - lo->x;
    float dz = hi->z - lo->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void Unlink(Node *n)
{
    if (n->prev != 0) {
        n->prev->next = n->next;
        if (n->next != 0)
            n->next->prev = n->prev;
        n->prev = 0;
    }
}

static inline void Relink(Node *n, Vec4 *lo, Vec4 *hi, int pool, unsigned int flags)
{
    Unlink(n);
    n->pool = pool;
    func_0973F8(&D_00244FF8[pool], n, lo, hi, flags);
}

static inline void RefreshNode(Node *n, Obj *o)
{
    Vec4 lo;
    Vec4 hi;
    ModelEntry *entry = &o->model->entries[o->modelIndex];
    unsigned int flags;

    flags = (o->flags & 0x1420) | 1;
    if (entry->solid != 0)
        flags |= 0x80;
    if (entry->mask1 != 0)
        flags |= 0x100;
    if (entry->mask2 != 0)
        flags |= 0x200;
    if (o->model->mode == 1)
        flags |= 0x800;
    if ((o->flags >> 3) & 1)
        flags |= 0x400;

    if (func_083F28(&lo, &hi, n->owner))
        Relink(n, &lo, &hi, IsLarge(&lo, &hi), flags);
    else
        Unlink(n);
}

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_178800(Obj *o)
{
    Flight *f = o->flight;
    Node *n = o->node;
    Matrix3 spin;

    func_127410(&spin, &f->axis, 0.52359885f);
    func_1289F8(o, o, &spin);
    f->velocity.y -= 0.02777778f;
    AddTo(&o->pos, &f->velocity);
    if (o->pos.y < f->startHeight - 20.0f || SqrDistance2D(&f->target->pos, &o->pos) < 0.225625f) {
        func_178DA0(o);
        return;
    }
    RefreshNode(n, o);
    {
        Vec4 sphere;
        Vec4 hit;
        char info[0x20];
        float distance;

        Copy((Vec3 *)&sphere, &o->pos);
        sphere.w = 0.475f;
        func_179A08(f->target, -1, 8);
        n->flags |= 8;
        distance = func_01FFD8(&hit, info, &sphere, sphere.w, 0x28, 0, 0);
        n->flags &= ~8;
        func_179A08(f->target, ~8, 0);
        if (distance < sphere.w) {
            Copy(&o->pos, (Vec3 *)&hit);
            func_178DA0(o);
        }
    }
}
