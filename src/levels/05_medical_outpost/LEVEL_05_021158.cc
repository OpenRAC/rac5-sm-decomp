/* RAC5 role
 * Symbol: func_021158
 * Name: TestSphereAgainstWorld
 * Kind: descriptive
 * Subsystem: Collision / Queries
 * Confidence: high
 * Behavior: Tests a sphere against the static level mesh and then against
 *   every object registered in the two region tables whose boxes overlap the
 *   box around the sphere. An object is tested with its second or first shape
 *   list when it has one, else with its mesh. Each hit writes distance,
 *   position, normal and surface through the output pointers and stores the
 *   kind and address of the object in the hit record. It returns 1 when
 *   anything was hit, else 0.
 * Evidence: func_1102D0 tests the level mesh D_001F5E1C, func_093198
 *   collects the overlapping items of a region, func_01E310 tests a shape list
 *   and func_10F398 a mesh. Item kinds 2, 3 and 4 select where the object
 *   keeps its shapes; the meaning of the two filter arguments is only known as
 *   mask and value.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x021158; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x021158 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char count_00;
    char pad_01[3];
    int *shapes_04;
} ShapeList;

typedef struct {
    char pad_00[0xC];
    ShapeList *shapes_0C;
    ShapeList *shapes_10;
    void *mesh_14;
    char pad_18[0x1C];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants_04;
    void *mesh_08;
} ObjClass;

typedef struct {
    char pad_00[0x40];
    ObjClass *class_40;
    unsigned char variant_44;
} Obj;

typedef struct {
    unsigned short flags_00;
    unsigned char kind_02;
    char pad_03;
    Obj *object_04;
} Item;

typedef struct {
    unsigned short flags;
    unsigned short id;
} Surface;

typedef struct {
    Vec3 normal_00;
    Surface surface_0C;
    Obj *object_10;
    int kind_14;
} Hit;

typedef struct {
    char pad_00[0x68];
} Region;

extern void *D_001F5E1C;
extern Region D_0021B3F8[2];
extern Item **D_0021B4C8;

extern int func_01E310(float *distance, Vec3 *position, Vec3 *normal, Vec3 *center, float radius, int *shapes, int count, Obj *o);
extern int func_093198(Item **out, Region *region, Vec3 *low, Vec3 *high, int mask, int value);
extern unsigned char func_10F398(float *distance, Vec3 *position, Vec3 *normal, Surface *surface, Vec3 *center, float radius, void *mesh, Obj *o, unsigned int excluded);
extern int func_1102D0(float *distance, Vec3 *position, Vec3 *normal, Surface *surface, Vec3 *center, float radius, void *mesh, unsigned int excluded);

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline int CollectItems(Vec3 *low, Vec3 *high, int mask, int value)
{
    Item **out = D_0021B4C8;
    Region *region = D_0021B3F8;

    do {
        out += func_093198(out, region, low, high, mask, value);
        region++;
    } while (region < D_0021B3F8 + 2);
    return out - D_0021B4C8;
}

static inline void GetShapes(Item *item, Obj **object, void **mesh, ShapeList **shapes)
{
    Obj *o;
    Variant *v;

    switch (item->kind_02) {
    case 2:
        o = item->object_04;
        v = &o->class_40->variants_04[o->variant_44];
        *object = o;
        *mesh = v->mesh_14;
        *shapes = v->shapes_0C;
        break;
    case 3:
        o = item->object_04;
        *object = o;
        *mesh = o->class_40->mesh_08;
        *shapes = 0;
        break;
    case 4:
        o = item->object_04;
        *object = o;
        *mesh = o->class_40->mesh_08;
        *shapes = 0;
        break;
    default:
        *mesh = 0;
        *shapes = 0;
        break;
    }
}

static inline ShapeList *GetExtraShapes(Item *item)
{
    if (item->kind_02 == 2) {
        Obj *o = item->object_04;
        Variant *v = &o->class_40->variants_04[o->variant_44];

        return v->shapes_10;
    }
    return 0;
}

int func_021158(float *distance, Vec3 *position, Hit *hit, Vec3 *center, int mask, int value, float radius)
{
    int found = 0;
    Vec3 low;
    Vec3 high;
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    Obj *o;
    void *mesh;
    ShapeList *shapes;
    Item **it;
    Item **end;
    int count;

    if (func_1102D0(distance, position, &hit->normal_00, &hit->surface_0C, center, radius, D_001F5E1C, 0)) {
        found = 1;
        hit->kind_14 = 1;
    }
    low.x = center->x - radius;
    low.y = center->y - radius;
    low.z = center->z - radius;
    high.x = center->x + radius;
    high.y = center->y + radius;
    high.z = center->z + radius;
    count = CollectItems(&low, &high, mask, value);
    it = D_0021B4C8;
    end = it + count;
    for (; it != end; it++) {
        Item *item = *it;
        ShapeList *extra;

        GetShapes(item, &o, &mesh, &shapes);
        extra = GetExtraShapes(item);
        if (extra != 0) {
            if (func_01E310(distance, position, &hit->normal_00, center, radius, extra->shapes_04, extra->count_00, o)) {
                found = 1;
                hit->kind_14 = item->kind_02;
                hit->object_10 = item->object_04;
                hit->surface_0C.flags = 0;
                hit->surface_0C.id = 0;
            }
        } else if (shapes != 0) {
            if (func_01E310(distance, position, &hit->normal_00, center, radius, shapes->shapes_04, shapes->count_00, o)) {
                found = 1;
                hit->kind_14 = item->kind_02;
                hit->object_10 = item->object_04;
                hit->surface_0C.flags = 0;
                hit->surface_0C.id = 0;
            }
        } else if (mesh != 0) {
            if (func_10F398(distance, position, &hit->normal_00, &hit->surface_0C, center, radius, mesh, o, 0)) {
                found = 1;
                hit->kind_14 = item->kind_02;
                hit->object_10 = item->object_04;
            }
        }
    }
    return found;
}
}
