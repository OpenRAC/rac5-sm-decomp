/* RAC5 role
 * Symbol: func_15F778
 * Name: UpdateDoorButton
 * Kind: descriptive
 * Subsystem: Objects / DoorButton
 * Confidence: high
 * Behavior: Per-frame update of a door button. In state 0, when the object
 *   the player stands on is this button and the player height above it is
 *   within 0.1, it plays a sound, enters state 1 and notifies the linked
 *   target. In state 1 it sinks by 1/30 per frame and enters state 2 once it
 *   has moved by 1, correcting the overshoot; each such frame its collision
 *   entry is unlinked and added again to the near or far pool with new bounds.
 *   Other states do nothing.
 * Evidence: Slot update of the original class DoorButton. func_0823F0 gives
 *   the bounds, func_0958E0 adds the entry to D_00238AF8 and func_081000
 *   starts a sound; D_0023E540 holds the player, whose field 0x334 is compared
 *   with the button. func_1C9018 acts on the first target pointer; its effect
 *   is not established here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x15F778; one complete USA placement
 */

/* LEVEL_10.REL:0x15F778 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 low;
    Vec4 high;
} Box;

typedef struct {
    char pad_00[0xC];
    int at_0C;
    int at_10;
    int at_14;
    char pad_18[0x1C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;
typedef struct Proxy Proxy;

struct Proxy {
    Proxy *next;
    char pad_04[0xB];
    unsigned char pool;
    Object *owner;
    Proxy **link;
};

struct Object {
    char pad_00[0x30];
    Vec4 position;
    Model *model;
    unsigned char part;
    unsigned char state;
    char pad_46[0xE];
    char **target;
    Proxy *proxy;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float depth;
};

typedef struct {
    char pad_00[0x334];
    Object *ground;
    char pad_338[8];
    float height;
} Player;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_range;
    float far_range;
} Sound;

typedef struct {
    char pad_00[0x68];
} Pool;

extern Player D_0023E540;
extern Sound *D_00210294;
extern Pool D_00238AF8[];

extern float fabsf(float x);
extern void func_081000(Object *object, Sound *sound, int a, int b, int c, int d, int e, int f, float g, float h, float i, float j);
extern void func_1C9018(char *object);
extern int func_0823F0(Vec4 *low, Vec4 *high, Object *object);
extern void func_0958E0(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ int IsFar(Box *box)
{
    float dx = box->high.x - box->low.x;
    float dz = box->high.z - box->low.z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Proxy *proxy)
{
    if (proxy->link != 0) {
        *proxy->link = proxy->next;
        if (proxy->next != 0)
            proxy->next->link = proxy->link;
        proxy->link = 0;
    }
}

static __inline__ void Move(Object *object)
{
    Box box;
    Proxy *proxy;
    Part *part = &object->model->parts[object->part];
    unsigned int flags = (object->flags & 0x1420) | 1;

    if (part->at_0C != 0)
        flags |= 0x80;
    if (part->at_10 != 0)
        flags |= 0x100;
    if (part->at_14 != 0)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    proxy = object->proxy;
    if (func_0823F0(&box.low, &box.high, proxy->owner)) {
        int far = IsFar(&box);
        Box *b = &box;
        int pool = far;

        Unlink(proxy);
        proxy->pool = far;
        func_0958E0(&D_00238AF8[pool], proxy, &b->low, &box.high, flags);
    } else {
        Unlink(proxy);
    }
}

static __inline__ int NearZero(float x, float limit)
{
    return fabsf(x) <= limit;
}

void func_15F778(Object *object)
{
    float step;

    switch (object->state) {
    case 0:
        if (D_0023E540.ground == object && (unsigned char)NearZero(D_0023E540.height, 0.1f)) {
            if (D_00210294 != 0)
                func_081000(object, D_00210294, 0, 0, 0, 0, 0, 1, D_00210294->volume, D_00210294->pitch, D_00210294->near_range, D_00210294->far_range);
            object->state = 1;
            func_1C9018(object->target[0]);
        }
        break;
    case 1:
        step = 0.033333335f;
        object->depth += step;
        object->position.y -= step;
        if (object->depth >= 1.0f) {
            object->state = 2;
            object->position.y += object->depth - 1.0f;
        }
        Move(object);
        break;
    }
}
