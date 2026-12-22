/* RAC5 role
 * Symbol: func_19A188
 * Name: SwapPairAndRelinkProxy
 * Kind: inferred
 * Subsystem: Collision / Object proxy
 * Confidence: medium
 * Behavior: Sets flag 0x20 on the object and on the second object of its
 *   pair and clears it on the first one. It then builds the object's collision
 *   flag word from its model entry and class, removes its proxy node from the
 *   current list and, when the object has bounds, inserts it into the grid for
 *   small or large objects; at the end it calls the second object's class
 *   callback if there is one.
 * Evidence: func_083F28 returns the low and high corners of the object and
 *   func_0973F8 links a node into one of the two grids D_00244FF8, as in the
 *   accepted proxy setup functions. The meaning of flag 0x20 and of the pair
 *   is inferred from this swap only.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19A188; one complete USA placement
 */

/* LEVEL_07.REL:0x19A188 */
typedef struct Object Object;
typedef struct Proxy Proxy;

struct Proxy {
    Proxy *next;
    char pad_04[0xB];
    unsigned char grid;
    Object *owner;
    Proxy *prev;
};

typedef struct {
    char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad_18[0x34 - 0x18];
} Model;

typedef struct {
    char pad_00[0x28];
    void (*changed)(Object *object);
} ClassMethods;

typedef struct {
    char pad_00[4];
    Model *models;
    char pad_08[8];
    ClassMethods *methods;
    char pad_14[0x3F - 0x14];
    unsigned char kind;
} Class;

typedef struct {
    Object *hidden;
    Object *shown;
} Pair;

struct Object {
    char pad_00[0x40];
    Class *class_data;
    unsigned char model;
    char pad_45[0x54 - 0x45];
    Pair *pair;
    Proxy *proxy;
    char pad_5C[8];
    int flags;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern Grid D_00244FF8[2];

extern int func_083F28(float *low, float *high, Object *object);
extern void func_0973F8(Grid *grid, Proxy *proxy, const float *low, const float *high, unsigned int flags);

static __inline__ void Unlink(Proxy *proxy)
{
    if (proxy->prev) {
        proxy->prev->next = proxy->next;
        if (proxy->next)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static __inline__ int IsLarge(const float *low, const float *high)
{
    float width = high[0] - low[0];
    float depth = high[2] - low[2];

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Relink(Proxy *proxy, int grid, const float *low, const float *high, unsigned int flags)
{
    unsigned int index = grid;

    Unlink(proxy);
    proxy->grid = grid;
    func_0973F8(&D_00244FF8[index], proxy, low, high, flags);
}

void func_19A188(Object *object)
{
    Pair *pair = object->pair;
    Proxy *proxy = object->proxy;
    Model *model;
    unsigned int base;
    unsigned int flags;
    float low[4];
    float high[4];

    object->flags |= 0x20;
    pair->shown->flags |= 0x20;
    pair->hidden->flags &= ~0x20;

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
    if (((unsigned int)object->flags >> 3) & 1)
        flags |= 0x400;

    if (func_083F28(low, high, proxy->owner))
        Relink(proxy, IsLarge(low, high), low, high, flags);
    else
        Unlink(proxy);
    if (pair->shown->class_data->methods->changed)
        pair->shown->class_data->methods->changed(pair->shown);
}
