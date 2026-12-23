/* RAC5 role
 * Symbol: func_1A9A00
 * Name: MutantMadCow::update
 * Kind: descriptive
 * Subsystem: Moby classes / MutantMadCow
 * Confidence: high
 * Behavior: Per-frame update of a mutant mad cow. While its state is below 5
 *   it counts a timer down and changes to state 6 when the timer is over or a
 *   target is very near, otherwise it keeps or looks for a target within 20
 *   units and changes to state 4 to run at it. Then the state decides: state 1
 *   waits for its animation, states 2 and 4 move to a goal or to the target
 *   and change state on arrival, state 5 changes to state 6, and state 6
 *   starts the explosion and removes the object. While it moves or hangs on
 *   another matrix its bounds are filed again in the collision grid.
 * Evidence: The class table names the method update of MutantMadCow.
 *   func_1EFA30 finds a nearby target, func_1EFF80 sets the state, func_1EFC30
 *   moves the object, func_081B70 computes its bounds and func_0951A0 files
 *   them in one of two grids, func_1AA100 spawns a burst and func_07C468
 *   releases the object. Which object the matrix at 0x78 belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A9A00; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1A9A00 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int solid;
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

typedef struct Proxy {
    struct Proxy *next;
    char pad_04[0xB];
    unsigned char far;
    Object *owner;
    struct Proxy *prev;
} Proxy;

typedef struct {
    float matrix[12];
} Frame;

typedef struct {
    char pad_00[4];
    Proxy proxy;
    char pad_1C[0x44];
    Vec3 goal;
    char pad_6C[8];
    Object *target;
    void *carrier;
    Frame carrier_frame;
    Frame local;
} Extra;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Class *class_40;
    unsigned char part;
    unsigned char state;
    char pad_46[0x12];
    Extra *extra;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

typedef struct {
    char pad_00[0x68];
} Pool;

extern Pool D_0024A578[];

extern int rand(void);
extern void func_07C468(Object *object, int notify);
extern int func_07C8B0(Object *object, int which);
extern int func_081B70(Vec4 *low, Vec4 *high, Object *object);
extern void func_0951A0(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_121EE8(Frame *out, void *in);
extern void func_126730(Object *object, Frame *local, void *carrier);
extern int func_1AA0F0(Object *object);
extern void func_1AA100(Object *object);
extern Object *func_1EFA30(Object *object, int visible, float radius);
extern int func_1EFC30(Object *object, Vec3 *goal, int mode);
extern void func_1EFF80(Object *object, unsigned char state);

static __inline__ unsigned int ProxyFlags(Object *object)
{
    Class *class_40 = object->class_40;
    Part *part = &class_40->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->solid == 0)
        flags = plain;
    if (part->second != 0)
        flags |= 0x100;
    if (part->third != 0)
        flags |= 0x200;
    if (class_40->mode == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(const Vec4 *low, const Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Proxy *proxy)
{
    if (proxy->prev) {
        proxy->prev->next = proxy->next;
        if (proxy->next)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static __inline__ void Insert(Proxy *proxy, Vec4 *low, Vec4 *high, int far, unsigned int flags)
{
    Unlink(proxy);
    proxy->far = far;
    func_0951A0(&D_0024A578[far], proxy, low, high, flags);
}

static __inline__ void Move(Proxy *proxy, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_081B70(&low, &high, proxy->owner) != 0) {
        Insert(proxy, &low, &high, IsFar(&low, &high), flags);
    } else {
        Unlink(proxy);
    }
}

static __inline__ void Refresh(Object *object, Extra *extra)
{
    Move(&extra->proxy, ProxyFlags(object) | 0x10);
}

static __inline__ void FollowCarrier(Object *object, Extra *extra)
{
    if (extra->carrier) {
        func_126730(object, &extra->local, extra->carrier);
        func_121EE8(&extra->carrier_frame, extra->carrier);
        Refresh(object, extra);
    }
}

void func_1A9A00(Object *object)
{
    Extra *extra = object->extra;

    if (object->state < 5) {
        object->timer -= 1.0f;
        if (object->timer < 0.0f || func_1EFA30(object, 0, 1.0f)) {
            func_1EFF80(object, 6);
        } else {
            if (extra->target == 0 || !func_1AA0F0(extra->target))
                extra->target = func_1EFA30(object, 1, 20.0f);
            if (extra->target)
                func_1EFF80(object, 4);
            else if (object->state == 4)
                func_1EFF80(object, 1);
        }
    }
    switch (object->state) {
    case 1:
        if (func_07C8B0(object, 0)) {
            if (extra->carrier == 0 && (rand() >> 30))
                func_1EFF80(object, 2);
            else
                func_1EFF80(object, 1);
        }
        FollowCarrier(object, extra);
        break;
    case 2: {
        int done = func_1EFC30(object, &extra->goal, 1);

        Refresh(object, extra);
        if (done)
            func_1EFF80(object, 1);
        break;
    }
    case 3:
        break;
    case 4: {
        int done = func_1EFC30(object, &extra->target->position, 2);

        Refresh(object, extra);
        if (done)
            func_1EFF80(object, 6);
        break;
    }
    case 5:
        func_1EFF80(object, 6);
        FollowCarrier(object, extra);
        break;
    case 6:
        func_1AA100(object);
        func_07C468(object, 1);
        break;
    }
}
