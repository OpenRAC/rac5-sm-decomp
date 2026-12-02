/* LEVEL_01.REL:0x01D880 clips a swept contact against the static mesh and dynamic collision objects. */
typedef struct Primitive Primitive;
typedef struct Grid Grid;
typedef struct Object Object;

typedef struct {
    unsigned char count;
    char padding_01[3];
    Primitive *items;
} PrimitiveList;

typedef struct {
    char padding_00[0xc];
    PrimitiveList *shapes;
    char padding_10[4];
    int detail;
    char padding_18[0x1c];
} Slot;

typedef struct {
    char padding_00[4];
    Slot *slots;
    int detail;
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
extern void func_01D110(float *, float *, const float *, const float *, const float *, float);
extern unsigned int func_110D08(void);
extern float func_01CF60(const float *, const float *, const float *, const float *, unsigned int, float, float);
extern float func_01D1E0(const float *, const float *, int, const Object *, float, float);
extern float func_01D4A8(const float *, const float *, Primitive *, int, const Object *, float, float);

static inline Object *describe(Node *node, int *detail, PrimitiveList **shapes)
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

float func_01D880(const float *start, const float *direction, int mask, int filter,
                 float length, float radius)
{
    Node **cursor, **it, **end;
    Grid *grid;
    int count;
    float endpoint[3], low[3], high[3];

    point_at(endpoint, start, direction, length);
    func_01D110(low, high, start, endpoint, direction, radius);
    length = func_01CF60(start, direction, low, high, func_110D08(), length, radius);
    point_at(endpoint, start, direction, length);
    func_01D110(low, high, start, endpoint, direction, radius);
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
        int detail;
        PrimitiveList *shapes;
        Object *object = describe(*it, &detail, &shapes);

        if (detail != 0)
            length = func_01D1E0(start, direction, detail, object, length, radius);
        else if (shapes != 0)
            length = func_01D4A8(start, direction, shapes->items, shapes->count, object, length, radius);
    }
    return length;
}

/* USA REL, pinned -O2 -G0. 20 isolated placements.
 * Representative body 680/704 bytes, 171 differing words, first difference +0x4.
 * Remaining work
 * Confirm the clipping state passed to the gather helper and the two region visits.
 */
