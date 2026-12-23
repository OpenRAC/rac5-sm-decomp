/* RAC5 role
 * Symbol: func_01C048
 * Name: FindFirstObjectOnSegment
 * Kind: descriptive
 * Subsystem: Collision / Segment queries
 * Confidence: medium
 * Behavior: Collects the objects of two pools along a segment that is given
 *   by a start, a direction and a length, and returns the first one that the
 *   segment hits, or 0. Objects whose class bit is missing in the class mask
 *   are skipped. An object is tested with the shape list of the requested
 *   detail level, or with its mesh when it has no such list.
 * Evidence: func_096218 fills the list D_00238BC8 from each record of
 *   D_00238AF8, func_01F988 tests a shape list and func_1146D0 is the accepted
 *   segment test against a mesh. The meaning of the mask and value of the
 *   collection is not established. The scoped object without data in the
 *   source stands for one slot of the retail frame that no retail instruction
 *   touches.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x01C048; one complete USA placement
 */

/* LEVEL_10.REL:0x01C048 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Mesh Mesh;
typedef struct Shape Shape;

typedef struct {
    unsigned char count;
    char pad_01[3];
    Shape *items;
} ShapeList;

typedef struct {
    char pad_00[0xC];
    ShapeList *shapes[2];
    Mesh *mesh;
    char pad_18[0x1C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    float matrix[16];
    Model *model;
    unsigned char part;
} Object;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    Object *object;
} Item;

typedef struct {
    char pad_00[0x68];
} Pool;

/* An object without data: its constructor and destructor have no code. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" {
extern Pool D_00238AF8[2];
extern Item **D_00238BC8;

extern int func_096218(Item **out, Pool *pool, const Vec3 *start, const Vec3 *direction, float length, int mask, int value);
extern int func_01F988(const Vec3 *start, const Vec3 *direction, Shape *items, int count, float length, float *matrix);
extern int func_1146D0(const Vec3 *start, const Vec3 *direction, Mesh *mesh, float length, float *matrix);
}

static inline int Collect(const Vec3 *start, const Vec3 *direction, float length, int mask, int value)
{
    Item **out = D_00238BC8;
    unsigned int i;

    for (i = 0; i < 2; i++)
        out += func_096218(out, &D_00238AF8[i], start, direction, length, mask, value);
    return out - D_00238BC8;
}

static inline int Hits(const Vec3 *start, const Vec3 *direction, float length, Object *object, int detail)
{
    Part *part = &object->model->parts[object->part];
    ShapeList *list = part->shapes[detail];

    if (list != 0)
        return func_01F988(start, direction, list->items, list->count, length, object->matrix);
    return func_1146D0(start, direction, part->mesh, length, object->matrix);
}

extern "C" Object *func_01C048(const Vec3 *start, const Vec3 *direction, int mask, int value, float length, int kinds, int detail)
{
    int count = Collect(start, direction, length, mask, value);
    Scope scope; /* unused; the retail frame reserves this slot (16 bytes with its padding) */
    Item **it = D_00238BC8;
    Item **end = it + count;

    for (; it != end; it++) {
        Object *object = (*it)->object;

        if (((kinds >> object->model->kind) ^ 1) & 1)
            continue;
        if (Hits(start, direction, length, object, detail))
            return object;
    }
    return 0;
}
