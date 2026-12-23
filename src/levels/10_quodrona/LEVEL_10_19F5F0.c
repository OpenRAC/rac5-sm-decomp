/* RAC5 role
 * Symbol: func_19F5F0
 * Name: HitObjectsNearby
 * Kind: descriptive
 * Subsystem: Actors / Contact damage
 * Confidence: medium
 * Behavior: Takes the point three units above the position of an actor and
 *   the box of three units around it, collects from the level grid at most 32
 *   objects of kind 2 that func_02B9E8 accepts, and tests the mesh of each
 *   against the sphere. Every object touched gets a hit of strength 1 with
 *   event 2 through the hit slot of its class, with the point, the up axis of
 *   the actor and the actor as source. Returns nothing.
 * Evidence: func_095E10 fills the shared candidate list at D_00238BC8,
 *   func_111830 tests a sphere against the mesh of a part and overwrites the
 *   point with the contact. LEVEL_10:19ED18 calls this body from an actor
 *   update. Which objects have kind 2 is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19F5F0; one complete USA placement
 */

/* LEVEL_10.REL:0x19F5F0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;

typedef struct Part {
    char pad00[0x14];
    void *mesh;
    char pad18[0x1C];
} Part;

typedef struct Class {
    char pad00[4];
    Part *parts;
    char pad08[0x18];
    int (*onHit)(Obj *target, int event, int a, Vec4 *point, Vec3 *dir, Obj *source, float damage);
} Class;

struct Obj {
    char pad00[0x20];
    Vec3 up;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    Class *cls;
    unsigned char part;
};

typedef struct Node {
    char pad00[2];
    unsigned char kind;
    char pad03;
    Obj *obj;
} Node;

typedef struct Region {
    char pad00[0x68];
} Region;

extern Region D_00238AF8[2];
extern Node **D_00238BC8;

extern int func_095E10(Node **list, Region *region, Vec4 *lo, Vec4 *hi, int a, int b);
extern char *func_02B9E8(Node *node);
extern int func_111830(Vec3 *pos, float radius, void *mesh, Obj *obj);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Around(Vec4 *lo, Vec4 *hi, const Vec3 *p, float r)
{
    lo->x = p->x - r;
    lo->y = p->y - r;
    lo->z = p->z - r;
    hi->x = p->x + r;
    hi->y = p->y + r;
    hi->z = p->z + r;
}

static __inline__ Node **Gather(Vec4 *lo, Vec4 *hi, int a, int b)
{
    Node **list = D_00238BC8;
    Region *region = D_00238AF8;

    do {
        list += func_095E10(list, region, lo, hi, a, b);
        region++;
    } while (region < D_00238AF8 + 2);
    return list;
}

static __inline__ int Collect(const Vec3 *center, float radius, Obj **found)
{
    int count = 0;
    Vec4 lo;
    Vec4 hi;
    Node **last;
    Node **node;
    Node **end;
    Obj **out;
    int nodes;

    Around(&lo, &hi, center, radius);
    last = Gather(&lo, &hi, 0x68, 0);
    out = found;
    nodes = last - D_00238BC8;
    node = D_00238BC8;
    end = node + nodes;
    for (; node != end; node++) {
        if ((*node)->kind == 2 && func_02B9E8(*node)) {
            if (count == 32)
                break;
            out[count++] = (*node)->obj;
        }
    }
    return count;
}

static __inline__ void *Mesh(const Obj *obj)
{
    const Part *part = obj->cls->parts + obj->part;

    return part->mesh;
}

static __inline__ void Hit(Obj *target, Vec4 *point, Obj *source, float damage)
{
    if (target->cls->onHit)
        target->cls->onHit(target, 2, 1, point, &source->up, source, damage);
}

void func_19F5F0(Obj *self)
{
    Vec3 center;
    Obj *found[32];
    int count;
    Obj **obj;
    Obj **last;

    Copy(&center, &self->pos);
    center.y += 3.0f;
    count = Collect(&center, 3.0f, found);
    obj = found;
    last = obj + count;
    for (; obj != last; obj++) {
        Obj *target = *obj;

        if (func_111830(&center, 3.0f, Mesh(target), target)) {
            Vec4 point;
            Vec4 *p = &point;

            point.x = center.x;
            point.y = center.y;
            point.z = center.z;
            point.w = 1.0f;
            Hit(target, p, self, 1.0f);
        }
    }
}
