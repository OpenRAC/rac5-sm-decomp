/* USA LEVEL_01:0x050BF8. Find the first matching object in a spatial query. */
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
} QueryClass;

typedef struct {
    char pad00[0x10];
    Vec3 normal;
} QuerySurface;

struct QueryObject {
    char pad00[0x20];
    Vec3 direction;
    char pad2C[4];
    Vec3 position;
    char pad3C[4];
    QueryClass *class_data;
    char pad44[0x10];
    QuerySurface *surface;
};

struct QueryNode {
    char pad00[2];
    unsigned char kind;
    char pad03;
    QueryObject *object;
};

typedef struct {
    char pad00[0x20];
    QueryObject *selected;
} QuerySelection;

extern Vec3 D_0020E5E8;
extern char D_0020E5F8[];
extern QuerySelection D_00238CC8;
extern unsigned int func_10F448(const char *name);

QueryObject *func_050BF8(QueryObject *center)
{
    Vec3 delta = D_0020E5E8;
    unsigned int signature = func_10F448(D_0020E5F8);
    Vec3 low, high;
    QueryNode **it, **end;
    QueryGrid *grid;

    subtract(&low, &center->position, &delta);
    high.x = center->position.x + delta.x;
    high.y = center->position.y + delta.y;
    high.z = center->position.z + delta.z;
    it = D_0022F7C8;
    for (grid = D_0022F6F8; grid < D_0022F6F8 + 2; grid++)
        it += func_095AA0(it, grid, &low, &high, 0x1FFF, 0x1430);
    end = D_0022F7C8 + (it - D_0022F7C8);

    for (it = D_0022F7C8; it != end; it++) {
        QueryNode *node = *it;
        QueryObject *object;

        if (node->kind != 5)
            continue;
        object = node->object;
        if (object->class_data->signature != signature)
            continue;
        if (!(0.0f < dot(&object->surface->normal, &center->direction)))
            return 0;
        D_00238CC8.selected = object;
        return object;
    }
    return 0;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 468 of 464 retail bytes.
 * First differing word at +0x0 (stack frame size).
 * Verify the query scratch/iteration layout and whether the bounds share the collision query's canonical vector type.
 */
