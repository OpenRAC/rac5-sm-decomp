/* RAC5 role
 * Symbol: func_196110
 * Name: Level04SecretDoor::update
 * Kind: descriptive
 * Subsystem: Moby classes / Level04SecretDoor
 * Confidence: high
 * Behavior: Frame update of the secret door. In state 0 it waits for flag
 *   0x200000 of the object, then sets flag 0x400, enters state 1 and calls
 *   func_027110 for index 0x9C. In state 1 it adds a fixed step to the door
 *   angle, stops at 120 degrees and enters state 2, rebuilds the object matrix
 *   from the closed matrix turned by the angle, and files the collision node
 *   again in the grid with new bounds and flags. Other states do nothing.
 * Evidence: The class table names this slot Level04SecretDoor::update.
 *   func_12FC58 builds a rotation, func_1310E8 multiplies two matrices,
 *   func_098950 removes and func_098368 inserts a collision node in the grids
 *   of D_00249EF8. The meaning of index 0x9C is not established.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x197540
 */

/* LEVEL_04.REL:0x197540 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 pos;
    float pad_3C;
} Matrix;

typedef struct {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[0x1C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    Object *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_pool;
    char pad_21;
    unsigned short extra;
    Matrix closed;
    float angle;
} Door;

struct Object {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 pos;
    float pad_3C;
    Model *model;
    unsigned char part;
    unsigned char state;
    char pad_46[0x12];
    Door *door;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char bytes[0x68];
} Pool;

extern Pool D_00249EF8[];

extern void func_027110(int index, unsigned char set, unsigned char clear);
extern void func_12FC58(Matrix *out, float angle);
extern void func_1310E8(Object *out, Matrix *a, Matrix *b);
extern void func_098950(Pool *pool, unsigned int handle);
extern void func_098368(Pool *pool, Door *node, Vec3 *low, Vec3 *high, unsigned int flags);

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ unsigned int BuildFlags(Object *o)
{
    Part *part = &o->model->parts[o->part];
    unsigned int keep = o->flags & 0x1420;
    unsigned int plain = keep | 1;
    unsigned int flags = keep | 0x81;

    if (part->word_0C == 0)
        flags = plain;
    if (part->word_10 != 0)
        flags |= 0x100;
    if (part->word_14 != 0)
        flags |= 0x200;
    if (o->model->kind == 1)
        flags |= 0x800;
    if ((o->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_098950(pool, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ void Insert(Door *node, int pool, Vec3 *low, Vec3 *high, unsigned int flags)
{
    Release(&D_00249EF8[node->pool], &node->handle);
    node->pool = pool;
    func_098368(&D_00249EF8[pool], node, low, high, flags);
}

static __inline__ void Refile(Door *node)
{
    Vec3 low;
    Vec3 high;
    Object *owner = node->owner;

    Add(&low, &node->low, &owner->pos);
    Add(&high, &node->high, &owner->pos);
    Insert(node, node->next_pool, &low, &high, BuildFlags(owner) | node->extra);
}

void func_196110(Object *o)
{
    Door *door = o->door;
    Matrix turn;

    switch (o->state) {
    case 0:
        if (o->flags & 0x200000) {
            o->state = 1;
            o->flags |= 0x400;
            func_027110(0x9C, 1, 0xFF);
        }
        break;
    case 1:
        door->angle += (0.011635530f * STEP);
        if (door->angle >= 2.0943952f) {
            door->angle = 2.0943952f;
            o->state = 2;
        }
        func_12FC58(&turn, -door->angle);
        func_1310E8(o, &turn, &door->closed);
        Copy(&o->pos, &door->closed.pos);
        Refile(door);
        break;
    }
}
