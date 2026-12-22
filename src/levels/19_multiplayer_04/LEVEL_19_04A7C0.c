/* RAC5 role
 * Symbol: func_04A7C0
 * Name: FindZipLineAhead
 * Kind: descriptive
 * Subsystem: Player / Zip line
 * Confidence: high
 * Behavior: Builds a box that extends two units around the object, collects
 *   the registered objects in both pools and takes the first one of kind 5
 *   whose class is ZipLineController. When its surface normal points the same
 *   way as the object's forward direction, it is stored as the current target
 *   in D_001EB778 and returned. Otherwise the result is null.
 * Evidence: D_001C4728 is the text ZipLineController, which func_0F06A8
 *   hashes into the class name compared here, and D_001C4718 holds the three
 *   extents of 2. The kind value 5 is not explained.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x04A7C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x04A7C0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 min;
    float pad0C;
    Vec3 max;
    float pad1C;
    float spare[4];
} Box;

typedef struct {
    char pad00[0x24];
    int name;
} ClassInfo;

typedef struct {
    char pad00[0x10];
    Vec3 normal;
} Surface;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
    float pad2C;
    Vec3 pos;
    float pad3C;
    ClassInfo *cls;
    char pad44[0x54 - 0x44];
    Surface *surface;
} Object;

typedef struct {
    char pad00[2];
    unsigned char kind;
    char pad03;
    Object *object;
} Entry;

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    char pad00[0x20];
    Object *target;
} Tracker;

extern Vec3 D_001C4718;
extern char D_001C4728[];
extern Pool D_001DE578[2];
extern Entry **D_001DE648;
extern Tracker D_001EB778;

extern int func_0F06A8(char *name);
extern int func_086B38(Entry **out, Pool *pool, Vec3 *min, Vec3 *max, int a, int b);

static __inline__ Entry **Gather(Vec3 *min, Vec3 *max, int a, int b)
{
    Entry **out = D_001DE648;
    Pool *pool = D_001DE578;

    do {
        out += func_086B38(out, pool, min, max, a, b);
        pool++;
    } while (pool < D_001DE578 + 2);
    return out;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void SetBox(Box *box, Vec3 *center, Vec3 *extent)
{
    box->min.x = center->x - extent->x;
    box->min.y = center->y - extent->y;
    box->min.z = center->z - extent->z;
    box->max.x = center->x + extent->x;
    box->max.y = center->y + extent->y;
    box->max.z = center->z + extent->z;
}

static __inline__ void SetBox2(Vec3 *min, Vec3 *max, Vec3 *center, Vec3 *extent)
{
    min->x = center->x - extent->x;
    min->y = center->y - extent->y;
    min->z = center->z - extent->z;
    max->x = center->x + extent->x;
    max->y = center->y + extent->y;
    max->z = center->z + extent->z;
}

Object *func_04A7C0(Object *o)
{
    Vec3 extent;
    Box box;
    Entry **last;
    Entry **list;
    Entry **p;
    Entry **end;
    Object *found;
    int name;
    int count;
    Vec3 *min;

    extent = D_001C4718;
    name = func_0F06A8(D_001C4728);
    SetBox(&box, &o->pos, &extent);
    min = &box.min;
    last = Gather(min, &box.max, 0x1FFF, 0x1430);
    list = D_001DE648;
    count = last - list;
    p = list;
    end = p + count;
    for (; p != end; p++) {
        if ((*p)->kind != 5)
            continue;
        found = (*p)->object;
        if (found->cls->name != name)
            continue;
        if (Dot(&found->surface->normal, &o->forward) > 0.0f) {
            D_001EB778.target = found;
            return found;
        }
        break;
    }
    return 0;
}
