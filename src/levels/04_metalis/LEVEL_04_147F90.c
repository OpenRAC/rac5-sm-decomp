/* RAC5 role
 * Symbol: func_147F90
 * Name: MoveActorTowardPoint
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Moves an actor toward a point for one frame. When the landing
 *   animation 7 plays it waits until it ends. It then runs the movement step,
 *   and when the step reports a contact with an object that may carry others
 *   and whose axes have unit length, it stores that object and a copy of its
 *   matrix as the ground. It updates the actor's node in the coarse or fine
 *   collision grid and chooses the next animation from the movement state. An
 *   actor that sinks 10 units below the water level is destroyed and the
 *   function returns 2; otherwise it returns the result of the movement step,
 *   or 0 while it waits.
 * Evidence: The caller at LEVEL_01:0x13AB90 passes an actor, a target
 *   position and a steering record. func_1E3050 is the movement step,
 *   func_0851A0 gives the bounding box, func_098668 inserts the node into one
 *   of the grids at D_00249EF8, func_080188 starts an animation and
 *   func_07FAE8 destroys an object. That D_0024F984 is the water level is
 *   inferred from its comparison with the height.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x147F90; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x147F90 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x0C];
    int flag0C;
    int flag10;
    int flag14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[8];
    struct ClassData *data;
    char pad14[0x2B];
    unsigned char kind;
} Model;

typedef struct ClassData {
    char pad00[0x3C];
    int flags;
} ClassData;

typedef struct {
    char pad00[0x40];
    int state;
} Motion;

typedef struct Node {
    struct Node *next;
    char pad04[8];
    unsigned short flags;
    unsigned char kind;
    unsigned char far;
    struct Object *owner;
    struct Node **link;
    char pad18[4];
    Motion motion;
    char pad60[0x14];
    struct Object *ground;
    Vec3 groundRows[4];
    char padA8[0x40];
    unsigned int extraFlags;
} Node;

typedef struct Object {
    Vec4 rows[3];
    Vec4 position;
    Model *model;
    unsigned char index;
    char pad45[0x13];
    Node *node;
    char pad5C[8];
    unsigned int flags;
} Object;

typedef struct {
    char pad00[0x3C];
    int animation;
} Steering;

typedef struct {
    int kind;
    Object *object;
    int pad08[2];
} Contact;

typedef struct {
    char pad00[0x68];
} Grid;

extern Grid D_00249EF8[];
extern float D_0024F984;

extern void func_07FAE8(Object *object, int notify);
extern int func_07FF30(Object *object, int mode);
extern void func_080188(Object *object, unsigned int animation, int a, int b, float x, float y);
extern int func_0802A0(Object *object);
extern int func_0851A0(Vec4 *low, Vec4 *high, Object *object);
extern void func_098668(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_12FA10(Vec3 *out, Vec4 *in);
extern int func_1E3050(Motion *motion, Object *object, Vec3 *target, Steering *steering, Contact *contact);

static __inline__ int IsUnit(Vec4 *v)
{
    return __builtin_fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 1e-05f;
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    ModelEntry *entry = &object->model->entries[object->index];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->flag0C == 0)
        flags = plain;
    if (entry->flag10 != 0)
        flags |= 0x100;
    if (entry->flag14 != 0)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Node *node)
{
    if (node->link) {
        *node->link = node->next;
        if (node->next)
            node->next->link = node->link;
        node->link = 0;
    }
}

static __inline__ void Relink(Node *node, int far, Vec4 *low, Vec4 *high, unsigned int flags)
{
    int index = far;

    Unlink(node);
    node->far = far;
    func_098668(&D_00249EF8[index], node, low, high, flags);
}

static __inline__ void MoveNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0851A0(&low, &high, node->owner)) {
        int far = IsFar(&low, &high);

        Relink(node, far, &low, &high, flags);
    } else {
        Unlink(node);
    }
}

static __inline__ int IsResting(Motion *motion)
{
    return motion->state == 3 || motion->state == 4;
}

static __inline__ int IsSinking(Motion *motion)
{
    return motion->state == 4 || motion->state == 2;
}

static __inline__ int IsRolling(Motion *motion)
{
    return motion->state == 5 || motion->state == 6;
}

int func_147F90(Object *object, Vec3 *target, Steering *steering)
{
    int animation = func_0802A0(object);
    Node *node;
    Contact contact;
    int result;

    if (animation == 7) {
        if (!func_07FF30(object, 0))
            return 0;
        func_080188(object, steering->animation, 0, 1, 0.15f, 0.0f);
    }

    node = object->node;
    node->flags |= 8;
    result = func_1E3050(&node->motion, object, target, steering, &contact);
    if (contact.kind == 2) {
        if (contact.object && (contact.object->model->data->flags & 8) && (unsigned char)IsUnit(&contact.object->rows[0])
            && (unsigned char)IsUnit(&contact.object->rows[1]) && (unsigned char)IsUnit(&contact.object->rows[2])) {
            func_12FA10(node->groundRows, contact.object->rows);
            node->ground = contact.object;
        } else {
            node->ground = 0;
        }
    }
    MoveNode(node, NodeFlags(object) | node->extraFlags);

    if (animation != 5 && animation != 6 && IsResting(&node->motion)) {
        func_080188(object, 5, 1, 0, 0.15f, 0.53333336f);
    } else if ((unsigned char)IsSinking(&node->motion)) {
        if (animation == 5) {
            if (func_07FF30(object, 0))
                func_080188(object, 6, 0, 1, 0.15f, 0.0f);
        } else if (animation != 6) {
            func_080188(object, 6, 0, 1, 0.15f, 0.0f);
        }
        if (object->position.y <= D_0024F984 - 10.0f) {
            func_07FAE8(object, 1);
            return 2;
        }
    } else if (IsRolling(&node->motion)) {
        func_080188(object, 7, 0, 1, 0.15f, 0.0f);
    } else if (animation != steering->animation) {
        func_080188(object, steering->animation, 0, 1, 0.15f, 0.0f);
    }
    return result;
}
