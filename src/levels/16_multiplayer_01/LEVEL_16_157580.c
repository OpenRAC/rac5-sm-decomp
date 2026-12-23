/* RAC5 role
 * Symbol: func_157580
 * Name: StartTransition
 * Kind: inferred
 * Subsystem: Moby / State change
 * Confidence: medium
 * Behavior: Transition callback of an object. Runs func_016CE8 and sets
 *   state 10 with func_155FF8, builds the collision flags from the object
 *   flags and its shape record, and files the collision proxy with the current
 *   bounds in the small or the large pool. It then loads the timer of the
 *   state from the per-level table D_001CECD0.
 * Evidence: The setup code of the object registers this body as the
 *   transition callback of a target watcher. func_0748A0 returns the two
 *   corners of the bounds and func_086158 inserts a node into a collision
 *   grid; the pool is the large one when a side is longer than 8 units. The
 *   meaning of state 10 and of the timer is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x157580; one complete USA placement
 */

/* LEVEL_16.REL:0x157580 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Shape {
    char pad_00[0xC];
    int part_0C;
    int part_10;
    int part_14;
    char pad_18[0x34 - 0x18];
} Shape;

typedef struct Model {
    char pad_00[4];
    Shape *shapes;
    char pad_08[0x37];
    unsigned char mode;
} Model;

typedef struct Proxy {
    struct Proxy *next;
    char pad_04[0xB];
    unsigned char pool;
    void *owner;
    char pad_14[0x60 - 0x14];
    float timer;
} Proxy;

typedef struct Object {
    char pad_00[0x40];
    Model *model;
    unsigned char shape;
    char pad_45[0x13];
    Proxy *proxy;
    char pad_5C[8];
    unsigned int flags;
} Object;

typedef struct Pool {
    char pad_00[0x68];
} Pool;

extern Pool D_001DE3F8[];
extern struct {
    float values[4][8];
} D_001CECD0;
extern int D_001D04A0;
extern void func_016CE8(void *object);
extern void func_155FF8(Object *object, int state);
extern int func_0748A0(void *low, void *high, void *owner);
extern void func_086158(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static inline unsigned int GetProxyFlags(const Object *object)
{
    const Shape *shape = &object->model->shapes[object->shape];
    unsigned int kept = object->flags & 0x1420;
    unsigned int plain = kept | 1;
    unsigned int flags = kept | 0x81;

    if (shape->part_0C == 0)
        flags = plain;
    if (shape->part_10)
        flags |= 0x100;
    if (shape->part_14)
        flags |= 0x200;
    if (object->model->mode == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline int SelectPool(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void InsertProxy(Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags, int pool)
{
    proxy->pool = pool;
    func_086158(&D_001DE3F8[pool], proxy, low, high, flags);
}

static inline float GetTuning(int column)
{
    return D_001CECD0.values[D_001D04A0 - 16][column];
}

void func_157580(Object *object)
{
    Proxy *proxy = object->proxy;
    Vec4 low;
    Vec4 high;
    unsigned int flags;

    func_016CE8(object);
    func_155FF8(object, 10);
    flags = GetProxyFlags(object) | 0x10;
    if (func_0748A0(&low, &high, proxy->owner))
        InsertProxy(proxy, &low, &high, flags, SelectPool(&low, &high));
    proxy->timer = GetTuning(2);
}
