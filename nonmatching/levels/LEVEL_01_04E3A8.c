/* USA LEVEL_01:0x04E3A8. Select a nearby object for the player interaction. */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    char bytes[0x68];
} QueryGrid;

typedef struct QueryObject QueryObject;
typedef struct QueryNode QueryNode;

extern QueryGrid D_0022F6F8[2];
extern QueryNode **D_0022F7C8;
extern int func_095AA0(QueryNode **list, QueryGrid *grid, const Vec3 *low,
                       const Vec3 *high, int filter, int category);

static inline void subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

typedef struct {
    char pad00[0x24];
    unsigned int signature;
    char pad28[0x17];
    unsigned char group;
} QueryClass;

struct QueryObject {
    char pad00[0x20];
    Vec3 direction;
    char pad2C[4];
    Vec3 position;
    char pad3C[4];
    QueryClass *class_data;
    char pad44;
    unsigned char state;
    char pad46[0x12];
    QueryObject **owner;
    char pad5C[0x4E4];
    QueryObject *selected;
};

struct QueryNode {
    unsigned int unknown;
    QueryObject *object;
};

extern Vec3 D_0020E488;

int func_04E3A8(QueryObject *center)
{
    Vec3 low, high;
    QueryNode **it, **end;
    QueryGrid *grid;
    QueryObject *selected = 0;

    subtract(&low, &center->position, &D_0020E488);
    high.x = center->position.x + D_0020E488.x;
    high.y = center->position.y + D_0020E488.y;
    high.z = center->position.z + D_0020E488.z;
    it = D_0022F7C8;
    for (grid = D_0022F6F8; grid < D_0022F6F8 + 2; grid++)
        it += func_095AA0(it, grid, &low, &high, 0x69, 1);
    end = D_0022F7C8 + (it - D_0022F7C8);

    for (it = D_0022F7C8; it != end; it++) {
        QueryObject *object = (*it)->object;
        QueryClass *type = object->class_data;
        Vec3 delta;

        if (type->group == 1) {
            subtract(&delta, &object->position, &center->position);
            if (0.0f < dot(&delta, &center->direction))
                return 0;
        }
        if (type->signature == 0x8eff9fa6U) {
            if (object->state != 2) {
                subtract(&delta, &object->position, &center->position);
                if (0.0f < dot(&delta, &center->direction) &&
                    __builtin_fabsf(delta.y) < 0.25f)
                    selected = object;
            }
        } else if (type->signature == 0xf7886906U) {
            QueryObject *owner = *object->owner;

            if (object->state == 2 || (owner && owner != center))
                continue;
            subtract(&delta, &object->position, &center->position);
            if ((0.0f < dot(&delta, &center->direction) &&
                 __builtin_fabsf(delta.y) < 0.25f) || owner == center)
                selected = object;
        }
    }
    if (!selected)
        return 0;
    center->selected = selected;
    return 1;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 804 of 800 retail bytes.
 * First differing word at +0x14 (callee-saved register scheduling).
 * Recover the two grid query result count and bound lifetimes against the surrounding query callers.
 */
