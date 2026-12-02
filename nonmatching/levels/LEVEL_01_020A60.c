/* LEVEL_01.REL:0x020A60 runs a vertical collision probe and writes its distance on a hit. */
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
extern int func_1144B0(float *, Hit *, short *, const float *, int, float);
extern int func_1152E0(float *, Hit *, short *, const float *, int, Object *, float);
extern int func_01FD30(float *, Hit *, const float *, Primitive *, int, float *);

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

int func_020A60(float *out, Hit *hit, const float *high, int mask, int filter,
                 float distance, float radius)
{
    Node **cursor, **it, **end;
    Grid *grid;
    int count;
    float low[3];
    int found = 0;

    if (func_1144B0(&distance, hit, &hit->part, high, D_00206D9C, radius)) {
        found = 1;
        hit->kind = 1;
    }
    low[0] = high[0];
    low[1] = high[1] - distance;
    low[2] = high[2];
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
            if (func_1152E0(&distance, hit, &hit->part, high, detail, object, radius)) {
                found = 1;
                hit->kind = node->kind;
                hit->object = node->object;
            }
        } else if (shapes != 0 &&
                   func_01FD30(&distance, hit, high, shapes->items, shapes->count, object->transform)) {
            found = 1;
            hit->kind = node->kind;
            hit->part = 0;
            hit->object = node->object;
            hit->flags = 0;
        }
    }
    if (found)
        *out = distance;
    return found;
}

/* USA REL, pinned -O2 -G0. 14 isolated placements.
 * Representative body 596/636 bytes, 140 differing words, first difference +0x0.
 * Remaining work
 * Establish level-local vertical probe bindings and classify the shorter sibling family with
 * caller ABI evidence.
 */
