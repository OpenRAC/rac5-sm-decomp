/* RAC5 role
 * Symbol: func_174C08
 * Name: CollideRiderSpheres
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: Resolves the collisions of a ridden actor for one frame. For
 *   each of its five collision spheres it places the sphere in the world,
 *   reports a hit to up to 32 objects of one tagged kind that the sphere
 *   touches, and then tests the sphere against the level. When the level
 *   pushes it back, the part of the push along the surface normal and along
 *   the contact direction is removed before the push is added to the actor's
 *   position.
 * Evidence: func_095E10 lists the objects of the two grids D_00238AF8 around
 *   a sphere, func_111830 tests a sphere against an object's grid, func_1738C8
 *   sends the hit and func_01F3A8 returns the contact and the push. A contact
 *   with the actor itself is ignored. What the tagged objects are is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x174C08; one complete USA placement
 */

/* LEVEL_10.REL:0x174C08 */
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
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    char pad00[0x68];
} Region;

typedef struct {
    unsigned int id;
    char pad04[4];
    void *grid;
    char pad0C[0x14];
    int onHit;
} Class;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
    Class *type;
} Object;

typedef struct {
    int pad00;
    Object *object;
} Node;

typedef struct {
    char pad00[0x10];
    Object *object;
    int kind;
    char pad18[8];
} Hit;

typedef struct {
    Object *object;
    char pad04[0x10];
    Vec3 normal;
} Rider;

extern Sphere D_0022A670[5];
extern Region D_00238AF8[2];
extern Node **D_00238BC8;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_123C30(Vec4 *out, Object *object, Sphere *sphere);
extern int func_095E10(Node **list, Region *region, Vec4 *lo, Vec4 *hi, int a, int b);
extern Object *func_02B9E8(Node *node);
extern int func_111830(float radius, Vec4 *center, void *grid, Object *object);
extern void func_1738C8(Rider *rider, Object *object, float damage, int level, Vec4 *position);
extern int func_01F3A8(Vec4 *out, Vec4 *point, Vec4 *push, Vec4 *delta, float *distance, Hit *hit, Vec4 *center, int mask, float radius, int b, int c);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ float Dot(const Vec3 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Add(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Sub(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void SubScaled(Vec4 *d, const Vec3 *v, float k)
{
    d->x -= v->x * k;
    d->y -= v->y * k;
    d->z -= v->z * k;
}

static __inline__ unsigned char Normalize(Vec4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (squared < 2.384185791015625e-7f)
        return 0;
    scale = 1.0f / Sqrt(squared);
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

static __inline__ Node **Gather(Vec4 *lo, Vec4 *hi, int a, int b)
{
    Node **list = D_00238BC8;
    unsigned int i;

    for (i = 0; i < 2; i++)
        list += func_095E10(list, &D_00238AF8[i], lo, hi, a, b);
    return list;
}

static __inline__ Node **GatherSphere(const Vec4 *center, const Sphere *sphere, int a, int b)
{
    Vec4 lo;
    Vec4 hi;

    lo.x = center->x - sphere->radius;
    lo.y = center->y - sphere->radius;
    lo.z = center->z - sphere->radius;
    hi.x = center->x + sphere->radius;
    hi.y = center->y + sphere->radius;
    hi.z = center->z + sphere->radius;
    return Gather(&lo, &hi, a, b);
}

void func_174C08(Rider *rider)
{
    Object *self = rider->object;
    Vec4 *position = &self->position;
    Vec4 center;
    Vec4 out;
    Vec4 point;
    Vec4 push;
    Vec4 delta;
    Hit hit;
    Object *found[32];
    float distance;
    Sphere *sphere = D_0022A670;
    int limit = 32;
    int mask = 0x68;
    Sphere *last = D_0022A670 + 5;

    do {
        int count = 0;
        Object *object;
        Object *target;
        Node **cursor;
        Node **node;
        Node **end;
        int nodes;
        int i;

        func_123C30(&center, self, sphere);
        Add(&center, &center, position);
        cursor = GatherSphere(&center, sphere, mask, 0);
        nodes = cursor - D_00238BC8;
        node = D_00238BC8;
        end = node + nodes;
        for (; node != end; node++) {
            object = func_02B9E8(*node);
            if (object != 0 && object->type->id == 0x918DC9F3 && func_111830(sphere->radius, &center, object->type->grid, object)) {
                target = (*node)->object;
                if (target->type->onHit != 0) {
                    found[count++] = target;
                    if (count >= limit)
                        break;
                }
            }
        }
        for (i = 0; i < count; i++)
            func_1738C8(rider, found[i], 1.0f, 2, &center);
        if (!func_01F3A8(&out, &point, &push, &delta, &distance, &hit, &center, mask, sphere->radius, 0, 0))
            continue;
        if (hit.kind == 2 && hit.object == rider->object)
            continue;
        SubScaled(&push, &rider->normal, Max(Dot(&rider->normal, &push), 0.0f));
        {
            Vec4 away;

            Sub(&away, &point, position);
            SubScaled(&away, &rider->normal, Dot(&rider->normal, &away));
            if (Normalize(&away))
                SubScaled(&push, (Vec3 *)&away, Max(Dot((Vec3 *)&away, &push), 0.0f));
        }
        Add(position, position, &push);
    } while (++sphere != last);
}
