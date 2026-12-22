/* RAC5 role
 * Symbol: func_175680
 * Name: HitObjectsAtAxisEnds
 * Kind: descriptive
 * Subsystem: Actors / Contact damage
 * Confidence: medium
 * Behavior: Builds two points one right axis before and behind the object's
 *   position and the box around both with a margin of one unit. It collects
 *   the objects of the level grid in that box, keeps those accepted by
 *   func_02B9E8 whose collision grid touches one of the points within one
 *   unit, and stores at most 32. Each stored object then receives a hit of
 *   strength 1 with event 2 through the hit slot of its class.
 * Evidence: func_095E10 fills the shared candidate list at D_00238BC8,
 *   func_119340 widens a box by a sphere, and func_111830 tests a sphere
 *   against the collision grid of a part. func_02B9E8 only accepts objects
 *   with one known tag that have an entry in the slot table; which objects
 *   these are is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x175680; one complete USA placement
 */

/* LEVEL_10.REL:0x175680 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Obj Obj;

typedef struct Part {
    char pad00[0x14];
    void *grid;
    char pad18[0x1C];
} Part;

typedef struct Class {
    char pad00[4];
    Part *parts;
    char pad08[0x18];
    int (*onHit)(float damage, Obj *target, int event, int a, Vec4 *point, Vec4 *dir, Obj *source);
} Class;

struct Obj {
    Vec3 right;
    char pad0C[0x24];
    Vec3 pos;
    char pad3C[4];
    Class *cls;
    unsigned char part;
};

typedef struct Node {
    int pad;
    Obj *obj;
} Node;

typedef struct Region {
    char pad00[0x68];
} Region;

extern Region D_00238AF8[2];
extern Node **D_00238BC8;

extern void func_119340(Vec4 *lo, Vec4 *hi, Vec3 *pos, float radius);
extern int func_095E10(Node **list, Region *region, Vec4 *lo, Vec4 *hi, int a, int b);
extern char *func_02B9E8(Node *node);
extern int func_111830(float radius, Vec3 *pos, void *grid, Obj *obj);

static __inline__ void Add(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void AddNeg(Vec3 *d, Vec3 *a, Vec3 *b)
{
    float x;
    float y;
    float z;

    x = -b->x;
    d->x = a->x + x;
    y = -b->y;
    d->y = a->y + y;
    z = -b->z;
    d->z = a->z + z;
}

static __inline__ void Around(Vec4 *lo, Vec4 *hi, Vec3 *p, float r)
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

void func_175680(Obj **owner)
{
    Vec3 points[2];
    Vec4 lo;
    Vec4 hi;
    Obj *found[32];
    Obj *self;
    Obj *o;
    Part *part;
    Vec3 *p;
    Vec3 *stop;
    Node **cursor;
    Node **node;
    Node **end;
    void *grid;
    int count;
    int nodes;
    int i;

    self = *owner;
    Add(&points[0], &self->pos, &self->right);
    AddNeg(&points[1], &self->pos, &self->right);
    Around(&lo, &hi, &points[0], 1.0f);
    for (i = 1; i < 2; i++)
        func_119340(&lo, &hi, &points[i], 1.0f);
    cursor = Gather(&lo, &hi, -1, 0x701);
    count = 0;
    nodes = cursor - D_00238BC8;
    node = D_00238BC8;
    end = node + nodes;
    for (; node != end; node++) {
        if (func_02B9E8(*node) != 0) {
            o = (*node)->obj;
            part = o->cls->parts + o->part;
            grid = part->grid;
            for (p = points, stop = points + 2; p < stop; p++) {
                if (func_111830(1.0f, p, grid, o) != 0) {
                    found[count] = o;
                    count++;
                    if (count >= 32)
                        goto done;
                    break;
                }
            }
        }
    }
done:
    for (i = 0; i < count; i++)
        found[i]->cls->onHit(1.0f, found[i], 2, 1, 0, 0, *owner);
}
