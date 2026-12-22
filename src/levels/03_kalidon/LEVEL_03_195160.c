/* RAC5 role
 * Symbol: func_195160
 * Name: ActivateRedRobot
 * Kind: descriptive
 * Subsystem: Moby / Lvl3RedRobot
 * Confidence: high
 * Behavior: Turns the placement's resource offset into an address, or clears
 *   it when the resource is not loaded. With a resource the object claims a
 *   slot in it through func_157D30, enters mode 0 and gets two flags; without
 *   one it enters mode 1. Unless the placement is marked hidden, its grid node
 *   is initialized and registered with a collision mask in grid 0, or grid 1
 *   for bounds wider or deeper than 8 units. Two byte values and flags 0x5400
 *   are set last, and it always returns 1.
 * Evidence: The class callback table names this function as
 *   Lvl3RedRobot::activate, func_157D30 returns the claimed slot index, and
 *   func_0951A0 receives the grid, node, bounds and mask. The meaning of the
 *   bytes 0x1E and 0x32 is still unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x195160; one complete USA placement
 */

/* LEVEL_03.REL:0x195160 */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct ModelPart {
    char pad_00[0xC];
    int shape_0C;
    int shape_10;
    int shape_14;
    char pad_18[0x34 - 0x18];
} ModelPart;

typedef struct Model {
    char pad_00[4];
    ModelPart *parts_04;
    char pad_08[0x3F - 0x08];
    unsigned char kind_3F;
} Model;

typedef struct Grid {
    char pad_00[0x68];
} Grid;

typedef struct Object Object;

typedef struct GridNode {
    struct GridNode *next_00;
    char pad_04[0xE - 0x04];
    unsigned char kind_0E;
    unsigned char grid_0F;
    Object *owner_10;
    struct GridNode *prev_14;
} GridNode;

typedef struct Resource {
    char pad_00[0x40];
    int loaded_40;
} Resource;

typedef struct Placement {
    int resource_00;
    unsigned char hidden_04;
} Placement;

struct Object {
    char pad_00[0x40];
    Model *model_40;
    unsigned char part_44;
    unsigned char dead_45;
    unsigned char slot_46;
    char pad_47[0x54 - 0x47];
    Placement *placement_54;
    GridNode *node_58;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags_64;
    char pad_68[0x76 - 0x68];
    unsigned char value_76;
    unsigned char value_77;
};

extern int D_0021F414;
extern Grid D_0024A578[];
extern int func_157D30(int resource, Object *object, int mode);
extern int func_081B70(Vec4 *low, Vec4 *high, Object *object);
extern void func_0951A0(Grid *grid, GridNode *node, Vec4 *low, Vec4 *high, unsigned int mask);

static __inline__ int Resolve(Placement *placement)
{
    Resource *resource;

    if (placement->resource_00 == 0)
        return 0;
    resource = (Resource *)(D_0021F414 + placement->resource_00);
    if (resource->loaded_40 == 0) {
        placement->resource_00 = 0;
        return 0;
    }
    placement->resource_00 = (int)resource;
    return 1;
}

static __inline__ unsigned int CollisionMask(Object *object)
{
    Model *model = object->model_40;
    ModelPart *part = &model->parts_04[object->part_44];
    unsigned int base = object->flags_64 & 0x1420;
    unsigned int plain = base | 1;
    unsigned int shaped = base | 0x81;
    unsigned int mask;

    if (part->shape_0C != 0)
        mask = shaped;
    else
        mask = plain;
    if (part->shape_10 != 0)
        mask |= 0x100;
    if (part->shape_14 != 0)
        mask |= 0x200;
    if (model->kind_3F == 1)
        mask |= 0x800;
    if ((object->flags_64 >> 3) & 1)
        mask |= 0x400;
    return mask;
}

static __inline__ int IsWide(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Register(GridNode *node, Vec4 *low, Vec4 *high, unsigned int mask, int grid)
{
    node->grid_0F = grid;
    func_0951A0(&D_0024A578[grid], node, low, high, mask);
}

static __inline__ void InitNode(GridNode *node, Object *owner)
{
    node->owner_10 = owner;
    node->kind_0E = 2;
    node->prev_14 = 0;
    node->next_00 = 0;
}

int func_195160(Object *object)
{
    Placement *placement = object->placement_54;
    GridNode *node = object->node_58;

    if (Resolve(placement)) {
        object->slot_46 = func_157D30(placement->resource_00, object, 0);
        object->dead_45 = 0;
        object->flags_64 |= 0x20010;
    } else {
        object->dead_45 = 1;
    }
    if (placement->hidden_04 == 0) {
        Vec4 low;
        Vec4 high;
        unsigned int mask;

        InitNode(node, object);
        mask = CollisionMask(object) | 0x10;
        if (func_081B70(&low, &high, object))
            Register(node, &low, &high, mask, IsWide(&low, &high));
    }
    object->value_76 = 0x1E;
    object->value_77 = 0x32;
    object->flags_64 |= 0x5400;
    return 1;
}
