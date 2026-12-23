/* RAC5 role
 * Symbol: func_1561C0
 * Name: UpdateCarriedObject
 * Kind: descriptive
 * Subsystem: Objects / Carried items
 * Confidence: medium
 * Behavior: Runs one frame of an object by its state. State 4 becomes state
 *   0, state 2 runs the falling step, and state 3 either looks for a new
 *   carrier or drops the object. In state 1 a registered object has its
 *   bounding box computed again and its proxy moved to the grid that fits its
 *   size, or taken out of the grid when there is no box.
 * Evidence: func_1568D0 lets the object fall, func_156C70 tests the linked
 *   carrier, func_156B28 stores the found place and func_156620 changes the
 *   state. func_073F50 returns the bounding box and func_085AA0 files the
 *   proxy in one of the grids of D_001DE778. The kind of object is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1561C0; one complete USA placement
 */

/* LEVEL_18.REL:0x1561C0 */
typedef struct Object Object;
typedef struct Proxy Proxy;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad_18[0x34 - 0x18];
} Entry;

typedef struct {
    char pad_00[4];
    Entry *entries;
    char pad_08[0x37];
    unsigned char kind;
} Model;

struct Proxy {
    Proxy *next;
    char pad_04[0xB];
    unsigned char set;
    Object *object;
    Proxy **link;
};

typedef struct {
    char *carrier;
    Proxy proxy;
    char pad_1C[0x10];
    unsigned char registered;
} State;

typedef struct {
    char pad_00[0x68];
} Grid;

struct Object {
    char pad_00[0x40];
    Model *model;
    unsigned char index;
    unsigned char state;
    char pad_46[0x12];
    State *record;
    char pad_5C[8];
    unsigned int flags;
};

extern Grid D_001DE778[];

extern void func_1568D0(float step, Object *object);
extern int func_156C70(Object *object);
extern void func_156B28(Object *object);
extern void func_156620(Object *object, int state);
extern int func_073F50(Vec4 *low, Vec4 *high, Object *object);
extern void func_085AA0(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ void Unlink(Proxy *proxy)
{
    if (proxy->link != 0) {
        *proxy->link = proxy->next;
        if (proxy->next != 0)
            proxy->next->link = proxy->link;
        proxy->link = 0;
    }
}

static __inline__ int ChooseGrid(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Register(Proxy *proxy, Vec4 *low, Vec4 *high, int set, unsigned int flags)
{
    Unlink(proxy);
    proxy->set = set;
    func_085AA0(&D_001DE778[set], proxy, low, high, flags);
}

void func_1561C0(float step, Object *object)
{
    State *record = object->record;

    if (object->state == 4)
        object->state = 0;
    if (object->state == 2) {
        func_1568D0(step, object);
    } else if (object->state == 3) {
        if (func_156C70(object) == 0)
            func_156B28(object);
        else
            func_156620(object, 2);
    } else if (object->state == 1 && record->registered != 0) {
        Proxy *proxy = &record->proxy;
        Entry *entry = &object->model->entries[object->index];
        unsigned int common = object->flags & 0x1420;
        unsigned int flags = common | 1;
        Vec4 low;
        Vec4 high;

        if (entry->option_0C != 0)
            flags = common | 0x81;
        if (entry->option_10 != 0)
            flags |= 0x100;
        if (entry->option_14 != 0)
            flags |= 0x200;
        if (object->model->kind == 1)
            flags |= 0x800;
        if (object->flags >> 3 & 1)
            flags |= 0x400;
        if (func_073F50(&low, &high, proxy->object))
            Register(proxy, &low, &high, ChooseGrid(&low, &high), flags);
        else
            Unlink(proxy);
    }
}
