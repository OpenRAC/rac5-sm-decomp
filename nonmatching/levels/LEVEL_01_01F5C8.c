/* LEVEL_01.REL:0x01F5C8 pushes a point out of nearby collision shapes. */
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
    const Mesh *detail;
    char padding_18[0x1c];
} Slot;

typedef struct {
    char padding_00[4];
    Slot *slots;
    const Mesh *detail;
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
extern int D_00206D9C;
extern int func_095AA0(Node **, Grid *, const float *, const float *, int, int);
extern int func_113B78(float *, int, float);
extern int func_112B28(float *, const Mesh *, const float *, float);
extern void func_01EC60(float *, Primitive *, int, float *, float);

static inline Object *describe(Node *node, const Mesh **detail, PrimitiveList **shapes)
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

static inline void axis_bounds(float *low, float *high, const float *center, float radius)
{
    high[0] = center[0] + radius;
    high[1] = center[1] + radius;
    high[2] = center[2] + radius;
    low[0] = center[0] - radius;
    low[1] = center[1] - radius;
    low[2] = center[2] - radius;
}

void func_01F5C8(float *point, int mask, int filter, float radius)
{
    Node **cursor, **it, **end;
    Grid *grid;
    int count;
    float low[3], high[3];

    func_113B78(point, D_00206D9C, radius);
    axis_bounds(low, high, point, radius);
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
        const Mesh *detail;
        PrimitiveList *shapes;
        Object *object = describe(*it, &detail, &shapes);

        if (detail != 0)
            func_112B28(point, detail, object->transform, radius);
        else if (shapes != 0)
            func_01EC60(point, shapes->items, shapes->count, object->transform, radius);
    }
}

/* USA REL, pinned -O2 -G0. 20 isolated placements.
 * Representative body 476/520 bytes, 125 differing words, first difference +0x8.
 * Remaining work
 * Recover the query bounds and stack state from the two grid gather paths and their callers.
 */
