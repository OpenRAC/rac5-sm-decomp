/* Retained reconstruction for LEVEL_02.REL [0x16E730, 0x16E98C).
 *
 * The pinned SN link emitted 596 of 604 bytes. 151 words differ. First difference +0x0.
 *
 * CrateBotHouse callback table supplies its packed entry. Takes an object and returns 0/1.
 * An invalid parent is cleared before collision mutation.
 *
 * The next nonzero body belongs to a separately referenced cleanup callback.
 *
 * Recover the original inline object relocation and corroborate the grid-node declaration
 * with the adjacent callbacks.
 */

typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char enabled;
    unsigned char pad01[3];
    void *shape;
} CollisionShape;

typedef struct {
    unsigned char pad00[0x0c];
    int solid;
    void *effect;
    void *trigger;
    unsigned char pad18[0x10];
    float scale;
    unsigned char pad2c[8];
} CollisionPart;

typedef struct {
    unsigned char pad00[4];
    CollisionPart *parts;
    unsigned char pad08[0x37];
    unsigned char inherit;
} ObjectClass;

typedef struct {
    unsigned char bytes[0x68];
} Grid;

extern unsigned char *D_0021BD54;
extern Grid D_00246BF8[2];
extern int func_088610(Vec4 *, Vec4 *, Object *);



typedef struct {
    unsigned char pad00[0x0c];
    Object *parent;
} Controls;

typedef struct {
    unsigned int handle;
    unsigned char pad04[0x0a];
    unsigned char kind;
    unsigned char grid;
    Object *owner;
    unsigned int flags;
} GridNode;

struct Object {
    unsigned char pad00[0x40];
    ObjectClass *class_info;
    unsigned char part, state;
    unsigned char pad46[0x0e];
    Controls *controls;
    GridNode *node;
    unsigned char pad5c[8];
    unsigned int flags;
    unsigned char pad68[0x0e];
    unsigned char next_state, timer;
};

typedef struct {
    unsigned int count;
    Vec4 dimensions;
    float minimum, maximum;
} ShapeParams;

extern CollisionShape D_003AB138;
extern ShapeParams D_003AB110;
extern Vec4 D_0022CDF8;
extern void func_09BC40(Grid *, GridNode *, Vec4 *, Vec4 *, unsigned int);

int func_16E730(Object *obj)
{
    Controls *controls = obj->controls;
    GridNode *node;
    Vec4 low, high;
    ObjectClass *info;
    CollisionPart *part;
    unsigned int flags;
    int far;

    Object *resolved;

    if (!controls->parent)
        return 0;
    resolved = (Object *)(D_0021BD54 + (unsigned int)controls->parent);
    if (!resolved->class_info) {
        controls->parent = 0;
        return 0;
    }
    controls->parent = resolved;
    if (!(controls->parent->flags & 1))
        return 0;

    obj->state = 0;
    obj->next_state = 0x10;
    obj->timer = 0x10;

    if (!obj->class_info->parts[0].solid) {
        obj->class_info->parts[0].effect = &D_003AB138;
        D_003AB138.enabled = 1;
        D_003AB110.count = 4;
        D_003AB110.dimensions.w = D_0022CDF8.w;
        D_003AB110.maximum = 0.7f;
        D_003AB138.shape = &D_003AB110;
        D_003AB110.minimum = 0.4f;
        D_003AB110.dimensions.x = D_0022CDF8.x;
        D_003AB110.dimensions.y = D_0022CDF8.y;
        D_003AB110.dimensions.z = D_0022CDF8.z;
        obj->class_info->parts[obj->part].scale = 0.2f;
    }

    node = obj->node;
    node->kind = 2;
    node->owner = obj;
    node->flags = 0;
    node->handle = 0;
    info = obj->class_info;
    part = &info->parts[obj->part];
    flags = (obj->flags & 0x1420) | 1;
    if (part->solid)
        flags |= 0x80;
    if (part->effect)
        flags |= 0x100;
    if (part->trigger)
        flags |= 0x200;
    if (info->inherit == 1)
        flags |= 0x800;
    if (obj->flags & 8)
        flags |= 0x400;
    flags |= 0x10;
    if (func_088610(&low, &high, obj)) {
        far = high.x - low.x > 8.0f || high.z - low.z > 8.0f;
        node->grid = far;
        func_09BC40(&D_00246BF8[far], node, &low, &high, flags);
    }

    obj->next_state = 0x10;
    obj->timer = 0x10;
    return 1;
}
