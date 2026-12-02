/* LEVEL_01.REL:0x01F918 updates a swept probe against terrain and nearby collision shapes. */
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
typedef struct {
    char padding_00[0xc];
    short part;
    short flags;
    Object *object;
    int kind;
} Hit;

extern int D_00206D9C;
extern int func_095AA0(Node **, Grid *, const float *, const float *, int, int);
extern int func_113E90(float *, const float *, Hit *, short *, const float *, int, int);
extern int func_112F58(float *, const float *, Hit *, short *, const float *, int, Object *, int, float);
extern int func_01EF20(float *, const float *, Hit *, const float *, Primitive *, int, Object *, float);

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

static inline void axis_bounds(float *low, float *high, const float *center, float radius)
{
    high[0] = center[0] + radius;
    high[1] = center[1] + radius;
    high[2] = center[2] + radius;
    low[0] = center[0] - radius;
    low[1] = center[1] - radius;
    low[2] = center[2] - radius;
}

float func_01F918(const float *start, Hit *hit, const float *point,
                 int mask, int filter, int mode, float fraction)
{
    Node **cursor, **it, **end;
    Grid *grid;
    int count;
    float low[3], high[3];

    if (func_113E90(&fraction, start, hit, &hit->part, point, D_00206D9C, mode))
        hit->kind = 1;
    axis_bounds(low, high, point, fraction);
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
        Node *node = *it;
        int detail;
        PrimitiveList *shapes;
        Object *object = describe(node, &detail, &shapes);

        if (detail != 0) {
            if (func_112F58(&fraction, start, hit, &hit->part, point, detail, object, mode, fraction)) {
                hit->kind = node->kind;
                hit->object = node->object;
            }
        } else if (shapes != 0 &&
                   func_01EF20(&fraction, start, hit, point, shapes->items,
                               shapes->count, object, fraction)) {
            hit->kind = node->kind;
            hit->part = 0;
            hit->object = node->object;
            hit->flags = 0;
        }
    }
    return fraction;
}

/* USA REL, pinned -O2 -G0. 20 isolated placements.
 * Representative body 612/652 bytes, 132 differing words, first difference +0x0.
 * Remaining work
 * Verify hit-record aliases across the terrain and object calls, then revisit the entry frame.
 */
