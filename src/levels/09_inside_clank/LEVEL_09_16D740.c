/* RAC5 role
 * Symbol: func_16D740
 * Name: ActivateGrindrailLock
 * Kind: descriptive
 * Subsystem: Objects / Grind rail lock
 * Confidence: high
 * Behavior: Checks the lock index (1 to 11) of the setup and turns its
 *   stored offsets into object pointers, failing when one of the first three
 *   is empty or the third object has no class. When saved progress is enabled
 *   it marks the lock open or closed from the saved bit. It then initializes
 *   the proxy record, builds the collision flags, registers the proxy in the
 *   grid for small or large objects, sets the timer to 50 and returns 1; it
 *   returns 0 on failure.
 * Evidence: It is the activate callback of class GrindrailLock; offsets are
 *   added to the level base D_001F0894, func_026530 reads a saved bit, and
 *   func_07E810 with func_0919C8 is the bounds and grid registration used by
 *   other accepted objects. The meaning of the referenced objects is unknown.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x16D740; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x16D740 */
typedef struct Object Object;

typedef union {
    unsigned int offset;
    Object *object;
} Reference;

typedef struct {
    Reference first;
    Reference second;
    Reference required;
    int index;
    Reference optional;
} Setup;

typedef struct {
    unsigned short handle;
    unsigned char state;
    unsigned char grid;
    Object *owner;
    char pad_08[0x40];
    int unk_48;
    int unk_4C;
    unsigned char locked;
} Proxy;

typedef struct {
    char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad_18[0x34 - 0x18];
} Model;

typedef struct {
    char pad_00[4];
    Model *models;
    char pad_08[0x37];
    unsigned char kind;
} Class;

struct Object {
    char pad_00[0x40];
    Class *class_data;
    unsigned char model;
    char pad_45[0xF];
    Setup *setup;
    Proxy *proxy;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xF];
    unsigned char timer;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern char *D_001F0894;
extern unsigned char D_001DFF6C;
extern Grid D_00216E78[2];

extern unsigned int func_026530(int index, unsigned int bit);
extern int func_07E810(float *low, float *high, Object *object);
extern void func_0919C8(Grid *grid, Proxy *proxy, const float *low, const float *high, unsigned int flags);

static __inline__ int Resolve(Reference *reference)
{
    if (reference->offset == 0)
        return 0;
    reference->object = (Object *)(D_001F0894 + reference->offset);
    return 1;
}

static __inline__ int ResolveActive(Reference *reference)
{
    Object *object;

    if (reference->offset == 0)
        return 0;
    object = (Object *)(D_001F0894 + reference->offset);
    if (object->class_data == 0) {
        reference->object = 0;
        return 0;
    }
    reference->object = object;
    return 1;
}

static __inline__ int IsLarge(const float *low, const float *high)
{
    float width = high[0] - low[0];
    float depth = high[2] - low[2];

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Link(Proxy *proxy, int grid, const float *low, const float *high, unsigned int flags)
{
    proxy->grid = grid;
    func_0919C8(&D_00216E78[grid], proxy, low, high, flags);
}

static __inline__ void InitProxy(Proxy *proxy, Object *object)
{
    proxy->state = 2;
    proxy->handle = 0xFFFF;
    proxy->owner = object;
}

static __inline__ void Register(Object *object, Proxy *proxy)
{
    Model *model;
    unsigned int base;
    unsigned int flags;
    float low[4];
    float high[4];

    base = object->flags & 0x1420;
    model = &object->class_data->models[object->model];
    flags = base | 1;
    if (model->option_0C)
        flags = base | 0x81;
    if (model->option_10)
        flags |= 0x100;
    if (model->option_14)
        flags |= 0x200;
    if (object->class_data->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    if (func_07E810(low, high, object))
        Link(proxy, IsLarge(low, high), low, high, flags);
}

int func_16D740(Object *object)
{
    Setup *setup = object->setup;
    Proxy *proxy;
    unsigned int index = setup->index - 1;

    if (index >= 11)
        return 0;
    setup->index = index;
    if (!Resolve(&setup->first))
        return 0;
    if (!Resolve(&setup->second))
        return 0;
    if (!ResolveActive(&setup->required))
        return 0;
    ResolveActive(&setup->optional);

    proxy = object->proxy;
    if (D_001DFF6C) {
        proxy->unk_4C = 0;
        proxy->unk_48 = 0;
        if (func_026530(0x4E, (unsigned char)setup->index))
            proxy->locked = 0;
        else
            proxy->locked = 1;
    }
    InitProxy(proxy, object);
    Register(object, proxy);
    object->timer = 50;
    return 1;
}
