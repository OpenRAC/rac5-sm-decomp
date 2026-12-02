/* Retained reconstruction for LEVEL_02.REL [0x180210, 0x180458).
 *
 * The gnu-ee-trial-divpad SN link emitted 584 of 584 bytes. 138 words differ. First
 * difference +0x0.
 *
 * Packed init callback takes an object and returns 0/1. The required driver fixup has no
 * class_info check. Optional links and the end reference are validated.
 *
 * Recover the pointer-to-offset fixup and the exact grid flag expression. Add independently
 * proven placement bindings for the relocation base, grid array and two call roles.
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
    Object *links[2];
    Object *driver;
    float arc, first_time, second_time;
    Object *end_link;
} Controls;

typedef struct {
    short id;
    unsigned char kind;
    unsigned char grid;
    Object *owner;
    float scale;
} GridNode;

struct Object {
    unsigned char pad00[0x40];
    ObjectClass *class_info;
    unsigned char part;
    unsigned char pad45[0x0f];
    Controls *controls;
    GridNode *node;
    unsigned char pad5c[8];
    unsigned int flags;
    unsigned char pad68[0x0f];
    unsigned char timer;
};

extern void func_09B940(Grid *, GridNode *, Vec4 *, Vec4 *, unsigned int);

int func_180210(Object *obj)
{
    Controls *controls = obj->controls;
    GridNode *node = obj->node;
    Vec4 low, high;
    ObjectClass *info;
    CollisionPart *part;
    unsigned int flags;
    int far;
    unsigned int i;

    if (!controls->driver)
        return 0;
    controls->driver = (Object *)(D_0021BD54 + (unsigned int)controls->driver);

    obj->flags |= 0x40;
    controls->first_time = (controls->first_time * (1.0f / 30.0f)) * 0.5f;
    controls->second_time = (controls->second_time * (1.0f / 30.0f)) * 0.5f;
    controls->arc = (controls->arc * 3.14159274f) / 180.0f;
    obj->timer = 0x50;
    node->scale = 1.0f;
    node->kind = 2;
    node->id = -1;
    node->owner = obj;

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
    if (func_088610(&low, &high, obj)) {
        far = high.x - low.x > 8.0f || high.z - low.z > 8.0f;
        node->grid = far;
        func_09B940(&D_00246BF8[far], node, &low, &high, flags);
    }

    for (i = 0; i < 2; ++i) {
        if (controls->links[i]) {
            Object *resolved = (Object *)(D_0021BD54 + (unsigned int)controls->links[i]);
            controls->links[i] = resolved->class_info ? resolved : 0;
        }
    }
    if (controls->end_link) {
        Object *resolved = (Object *)(D_0021BD54 + (unsigned int)controls->end_link);
        controls->end_link = resolved->class_info ? resolved : 0;
    }
    return 1;
}
