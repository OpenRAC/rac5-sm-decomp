/* LEVEL_01.REL:0x01E928 clips a swept contact whose radius varies by distance. */
typedef struct Primitive Primitive;
typedef struct Grid Grid;
typedef struct Object Object;
typedef struct Mesh Mesh;

typedef struct {
    unsigned char count;
    char padding_01[3];
    Primitive *items;
} PrimitiveList;

typedef struct {
    char padding_00[0xc];
    PrimitiveList *shapes;
    char padding_10[4];
    Mesh *detail;
    char padding_18[0x1c];
} Slot;

typedef struct {
    char padding_00[4];
    Slot *slots;
    Mesh *detail;
} ObjectClass;

struct Object {
    float transform[16];
    ObjectClass *object_class;
    unsigned char slot;
};

typedef struct {
    char padding_00[2];
    unsigned char kind;
    char padding_03;
    Object *object;
} Node;

struct Grid {
    char padding_00[0x68];
};

extern Grid D_0022F6F8[2];
extern Node **D_0022F7C8;
extern int func_095AA0(Node **, Grid *, const float *, const float *, int, int);
extern void func_01E028(float *, float *, const float *, const float *, const float *, float, float);
extern unsigned int func_110D08(void);
extern float func_01DE20(const float *, const float *, const float *, const float *, unsigned int, int, float, float, float);
extern float func_01E108(const float *, const float *, Mesh *, const float *, unsigned int, float, float, float);
extern float func_01E420(const float *, const float *, Primitive *, int, const Object *, float, float, float);

static inline Object *describe(Node *node, Mesh **detail, PrimitiveList **shapes)
{
    Object *object = node->object;

    switch (node->kind) {
    case 2: {
        Slot *slot = &object->object_class->slots[object->slot];
        *detail = slot->detail;
        *shapes = slot->shapes;
        break;
    }
    case 3:
    case 4:
        *detail = object->object_class->detail;
        *shapes = 0;
        break;
    default:
        *detail = 0;
        *shapes = 0;
        break;
    }
    return object;
}

static inline void point_at(float *out, const float *start, const float *direction, float length)
{
    out[0] = start[0] + direction[0] * length;
    out[1] = start[1] + direction[1] * length;
    out[2] = start[2] + direction[2] * length;
}

float func_01E928(const float *start, const float *direction, int mask, int filter, int mode,
                 float length, float radius, float end_radius)
{
    Node **cursor, **it, **end;
    Grid *grid;
    int count;
    float endpoint[3], low[3], high[3];
    float slope;

    point_at(endpoint, start, direction, length);
    func_01E028(low, high, start, endpoint, direction, radius, end_radius);
    slope = (end_radius - radius) / length;
    length = func_01DE20(start, direction, low, high, func_110D08(), mode, length, radius, slope);
    if (length < 0.00048828125f)
        return length;
    point_at(endpoint, start, direction, length);
    func_01E028(low, high, start, endpoint, direction, radius, radius + slope * length);
    cursor = D_0022F7C8;
    grid = D_0022F6F8;

    do {
        cursor += func_095AA0(cursor, grid, low, high, mask, filter);
        grid++;
    } while (grid < D_0022F6F8 + 2);
    count = cursor - D_0022F7C8;
    it = D_0022F7C8;
    end = it + count;

    for (; it != end; it++) {
        Mesh *detail;
        PrimitiveList *shapes;
        Object *object = describe(*it, &detail, &shapes);

        if (detail != 0)
            length = func_01E108(start, direction, detail, object->transform, mode, length, radius, slope);
        else if (shapes != 0)
            length = func_01E420(start, direction, shapes->items, shapes->count, object, length, radius, slope);

        if (length < 0.00048828125f)
            return length;
    }
    return length;
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 20 isolated placements.
 * Representative body 796/820 bytes, 187 differing words, first difference +0x18.
 * Remaining work
 * Verify mesh and primitive dispatch arguments against caller data and recover the inner-loop
 * slope lifetime.
 */
