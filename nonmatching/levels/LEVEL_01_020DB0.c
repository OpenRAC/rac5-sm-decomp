/* LEVEL_01.REL:0x020DB0 queries swept collision shapes and always writes back the fraction. */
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

extern int func_095EA8(Node **, Grid *, const float *, const float *, int, int, float);
extern int func_1168D8(float *, Hit *, short *, const float *, const float *, int, Object *, int, float);
extern int func_01FF48(float *, Hit *, const float *, const float *, Primitive *, int, float *, float);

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

int func_020DB0(float *out, Hit *hit, const float *low, const float *high, int mask,
                 int filter, int mode, float fraction)
{
    int found = 0;
    Node **cursor = D_0022F7C8;
    Grid *grid = D_0022F6F8;
    Node **it, **end;
    int count;

    do {
        cursor += func_095EA8(cursor, grid, low, high, mask, filter, fraction);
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
            if (func_1168D8(&fraction, hit, &hit->part, low, high, detail, object, mode, fraction)) {
                found = 1;
                hit->kind = node->kind;
                hit->object = node->object;
            }
        } else if (shapes != 0 &&
                   func_01FF48(&fraction, hit, low, high, shapes->items, shapes->count,
                               object->transform, fraction)) {
            found = 1;
            hit->kind = node->kind;
            hit->part = 0;
            hit->object = node->object;
            hit->flags = 0;
        }
    }
    *out = fraction;
    return found;
}

/* USA REL, pinned -O2 -G0. 20 isolated placements.
 * Representative body 524/564 bytes, 115 differing words, first difference +0x1C.
 * Remaining work
 * Verify the running fraction and the module-specific gather and primitive bindings.
 */
