/* RAC5 role
 * Symbol: func_16B3F8
 * Name: ClankBotFlingerVehicle::update
 * Kind: descriptive
 * Subsystem: Moby classes / ClankBotFlingerVehicle
 * Confidence: high
 * Behavior: Per-frame update of the flinger bot that the player drives. It
 *   steers the bot from the pad unless state 4 is active, lowers its timer,
 *   registers its bounds in the collision grid and runs the current state.
 *   State 0 looks for an object of a group to pick up and marks it, state 1
 *   fetches it, state 2 aims, state 3 throws it when an animation time is
 *   reached, and states 4 to 6 wait for another object or a timer before state
 *   0 comes back.
 * Evidence: The class table names the method update of
 *   ClankBotFlingerVehicle. func_08FEC8 and func_08FFD8 read the pad,
 *   func_204AE8 and func_204970 compute a ballistic launch, and func_09D490
 *   files the bounds. The meaning of the button masks and the names of the two
 *   objects that states 5 and 6 watch are not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16B3F8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x16B3F8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int first;
    int second;
    int third;
    char pad_18[0x1C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    char pad_08[0x37];
    unsigned char mode;
} Class;

typedef struct Object Object;

typedef struct Node {
    struct Node *next;
    char pad_04[0xA];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    struct Node *previous;
} Node;

typedef struct {
    Object *cargo;
    Object *first_dock;
    Object *second_dock;
    char pad_0C[0xA8];
    char motion[0x18];
    Node node;
    char pad_E4[0x2C];
    char marker[0x28];
    Vec3 landing;
    Object *target;
    char path[0x3C];
    unsigned char ready;
} Data;

typedef struct {
    Object *reference;
} Settings;

struct Object {
    char pad_00[0x30];
    Vec4 position;
    Class *class_data;
    unsigned char part;
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    Data *data;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
};

typedef struct {
    Object *members[24];
    char pad_60;
    unsigned char count;
} Group;

typedef struct {
    char pad_00[0x58];
    Group *group;
} Area;

typedef struct {
    int port;
    int stick;
} Pad;

typedef struct {
    char pad_00[0x68];
} Grid;

extern Area *D_00251E14;
extern float D_0025772C;
extern float D_002683F0[];
extern char D_00278930[];
extern float D_00278960[];
extern Grid D_0027E978[];
extern char D_003E2C60[];

extern void func_137B60(float *matrix, Object *object, int flag);
extern void func_0358F8(void *motion, Object *object, void *tuning);
extern Pad *func_08FEC8(int mask);
extern unsigned int func_0903C0(int stick);
extern unsigned int func_090350(int stick);
extern unsigned int func_0903F8(int stick);
extern unsigned int func_090388(int stick);
extern void func_204E00(Object *object, int forward, int back, float *setup);
extern void func_034FD0(void *motion, Object *object, void *tuning, float steer, float throttle);
extern int func_089D30(Vec4 *low, Vec4 *high, Object *object);
extern void func_09D490(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_035208(Object *object, int flag);
extern void func_0368F0(Object *object);
extern Object *func_0377D8(Object *object, Group *group, unsigned int count, float *setup);
extern void func_07FE28(void *marker, Vec3 *position, int kind, int time);
extern int func_08FFD8(int mask);
extern void func_16BAB0(Object *object, unsigned char from, unsigned char to);
extern int func_036F88(Object *object);
extern int func_0374F0(Object *object, float *matrix);
extern void func_16BBD8(Object *object);
extern int func_203FC0(Object *object);
extern float func_084A18(Object *object);
extern void func_204AE8(Object *object, void *path, void *place, float *setup, float height);
extern void func_204970(Object *object, Vec3 *landing, float *setup);

static __inline__ void Unlink(Node *node)
{
    if (node->previous) {
        node->previous->next = node->next;
        if (node->next)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static __inline__ int IsFar(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Insert(Node *node, Vec4 *low, Vec4 *high, unsigned int flags, int far)
{
    Unlink(node);
    node->far = far;
    func_09D490(&D_0027E978[far], node, low, high, flags);
}

static __inline__ unsigned int GetFlags(const Object *object)
{
    const Part *part = &object->class_data->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->first == 0)
        flags = plain;
    if (part->second != 0)
        flags |= 0x100;
    if (part->third != 0)
        flags |= 0x200;
    if (object->class_data->mode == 1)
        flags |= 0x800;
    if (((unsigned int)object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ void Register(Object *object, Node *node)
{
    unsigned int flags = GetFlags(object) | 0x10;
    Vec4 low;
    Vec4 high;

    if (func_089D30(&low, &high, node->owner))
        Insert(node, &low, &high, flags, IsFar(&low, &high));
    else
        Unlink(node);
}

static __inline__ void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_16B3F8(Object *object)
{
    float matrix[12];
    Data *data = object->data;
    Settings *settings = object->settings;

    data->ready = 0;
    if (object->state == 2 || object->state == 3)
        func_137B60(matrix, object, 0);
    if (object->state != 4) {
        Pad *pad;
        int forward;
        int back;

        func_0358F8(data->motion, object, D_00278930);
        pad = func_08FEC8(0x10);
        forward = func_0903C0(pad->stick) || func_090350(pad->stick);
        back = func_0903F8(pad->stick) || func_090388(pad->stick);
        func_204E00(object, forward, back, D_00278960);
    } else {
        func_034FD0(data->motion, object, D_00278930, 0.0f, 0.0f);
    }
    if (object->state != 4)
        object->timer -= 1.0f;
    Register(object, &data->node);
    func_035208(object, 0);

    switch (object->state) {
    case 0: {
        Group *group;
        Object *found;
        int taken = 0;

        func_0368F0(object);
        group = D_00251E14->group;
        found = func_0377D8(object, group, group->count, D_002683F0);
        if (found) {
            Vec3 position;

            Copy(&position, &found->position);
            position.y += 0.1f;
            func_07FE28(data->marker, &position, 2, 500);
            if (func_08FFD8(0x10) & 0x6000) {
                data->cargo = found;
                taken = 1;
                func_16BAB0(object, object->state, 1);
            }
        }
        if (!taken) {
            if (func_08FFD8(0x10) & 0x8000)
                func_16BAB0(object, object->state, 6);
            else if (func_08FFD8(0x10) & 0x1000)
                func_16BAB0(object, object->state, 5);
        }
        break;
    }
    case 1: {
        int result = func_036F88(object);

        if (result == 0)
            func_16BAB0(object, object->state, 0);
        else if (result == 1)
            func_16BAB0(object, object->state, 2);
        break;
    }
    case 2:
        if (!func_0374F0(object, matrix))
            func_16BAB0(object, object->state, 0);
        func_16BBD8(object);
        if (func_08FFD8(0x10) & 0x6000)
            func_16BAB0(object, object->state, 3);
        break;
    case 4:
        if (func_203FC0(object))
            func_16BAB0(object, object->state, 0);
        break;
    case 3:
        if (!func_0374F0(object, matrix)) {
            func_16BAB0(object, object->state, 0);
        } else if (func_084A18(object) >= D_0025772C) {
            data->cargo->flags &= ~0x1000;
            if (data->target)
                func_204AE8(object, data->path, D_003E2C60, D_00278960, settings->reference->position.y);
            else
                func_204970(object, &data->landing, D_00278960);
            func_16BAB0(object, object->state, 0);
        }
        break;
    case 5:
        func_0368F0(object);
        if (data->first_dock->state != 8)
            func_16BAB0(object, object->state, 0);
        break;
    case 6:
        func_0368F0(object);
        if (data->second_dock->state != 9)
            func_16BAB0(object, object->state, 0);
        break;
    }
}
