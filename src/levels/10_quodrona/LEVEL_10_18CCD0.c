/* RAC5 role
 * Symbol: func_18CCD0
 * Name: Level10Door::activate
 * Kind: descriptive
 * Subsystem: Moby classes / Level10Door
 * Confidence: high
 * Behavior: Activation callback of a sliding door. It turns the stored
 *   references of the settings record into pointers, needs a path of exactly
 *   two points, places the door on the first or second point according to its
 *   start mode, finds the entry of D_00211490 for its part key and registers
 *   its bounds. Returns 1 when active, 0 when a reference or the table entry
 *   is missing and -1 when a flag of the object forbids activation.
 * Evidence: The class table names the method activate of Level10Door.
 *   D_0020F9F4 is added to every stored reference, func_16D060 adds the door
 *   as listener of its lock with func_18DFD0 as callback, and func_0958E0
 *   files the bounds in the collision grid. The meaning of flag 0x200000 and
 *   of the mode numbers is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x18CCD0; one complete USA placement
 */

/* LEVEL_10.REL:0x18CCD0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned int key;
    char pad04[8];
} DoorKind;

typedef struct {
    char pad00[0xC];
    int first;
    int second;
    int third;
    char pad18[8];
    unsigned int key;
    char pad24[0x10];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char mode;
} Class;

typedef struct Object Object;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    struct Proxy *previous;
} Proxy;

typedef struct {
    Proxy proxy;
    char pad18;
    unsigned char active;
} State;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    Object *watched;
    char *volume;
    char *second_volume;
    Path *path;
    float duration;
    float rate;
    DoorKind *kind;
    int timer;
    char pad20[0x19];
    unsigned char opened;
    char pad3A[2];
    Object *lock;
    Object *third_object;
    char *area;
    Object *fourth_object;
    char *open_link;
    char *close_link;
} Settings;

struct Object {
    char pad00[0x30];
    Vec4 position;
    Class *class_data;
    unsigned char part;
    unsigned char mode;
    unsigned char step;
    char pad47[0x0D];
    Settings *settings;
    State *state;
    int id;
    char pad60[4];
    int flags;
    char pad68[8];
    float scale;
    char pad74[2];
    unsigned char alpha;
    unsigned char distance;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern DoorKind D_00211490[];
extern char *D_0020F9F4;
extern Pool D_00238AF8[];
extern void func_027FF0(int id);
extern int func_028028(int id);
extern void func_18DFD0(Object *object);
extern void func_16D060(Object *object, Object *listener, void (*callback)(Object *));
extern int func_0823F0(Vec4 *low, Vec4 *high, Object *object);
extern void func_0958E0(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ int ResolveObject(Object **reference)
{
    Object *object;

    if (*reference == 0)
        return 0;
    object = (Object *)(D_0020F9F4 + (int)*reference);
    if (object->class_data == 0) {
        *reference = 0;
        return 0;
    }
    *reference = object;
    return 1;
}

static __inline__ int ResolveData(char **reference)
{
    if (*reference == 0)
        return 0;
    *reference = D_0020F9F4 + (int)*reference;
    return 1;
}

static __inline__ void CopyPoint(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void InitProxy(Proxy *proxy, Object *owner, int kind)
{
    proxy->kind = kind;
    proxy->owner = owner;
    proxy->previous = 0;
    proxy->next = 0;
}

static __inline__ unsigned int ProxyFlags(Object *object)
{
    Part *part = &object->class_data->parts[object->part];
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

static __inline__ int IsFar(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Register(Object *object, Proxy *proxy, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0823F0(&low, &high, object)) {
        int far = IsFar(&low, &high);

        proxy->far = far;
        func_0958E0(&D_00238AF8[far], proxy, &low, &high, flags);
    }
}

int func_18CCD0(Object *object)
{
    Settings *settings = object->settings;
    State *state = object->state;
    const Vec4 *point;
    unsigned int key;
    unsigned int i;

    if (object->flags & 0x200000)
        return -1;
    if (object->mode >= 5)
        return 0;

    ResolveObject(&settings->watched);
    ResolveData(&settings->volume);
    ResolveData(&settings->second_volume);
    ResolveData(&settings->area);
    ResolveData(&settings->open_link);
    ResolveData(&settings->close_link);
    if (!ResolveData((char **)&settings->path))
        return 0;
    if (settings->path->count != 2)
        return 0;

    func_027FF0(object->id);
    if (ResolveObject(&settings->lock) && !func_028028(object->id)) {
        func_16D060(settings->lock, object, func_18DFD0);
        object->flags &= ~0x20;
    }
    if (object->mode == 3 && !ResolveObject(&settings->third_object))
        return 0;
    if (object->mode == 4 && !ResolveObject(&settings->fourth_object))
        return 0;

    if (object->mode == 0) {
        point = &settings->path->points[1];
        object->mode = 7;
        settings->opened = 1;
    } else {
        point = &settings->path->points[0];
        if (object->mode == 1)
            object->mode = 9;
        else if (object->mode == 2)
            object->mode = 10;
        else if (object->mode == 3)
            object->mode = 12;
        else if (object->mode == 4)
            object->mode = 13;
        settings->opened = 0;
    }

    object->scale = 1.0f;
    settings->rate = 1.0f / settings->duration * (1.0f / 30.0f);
    CopyPoint(&object->position, point);
    object->distance = 0x40;
    object->alpha = settings->second_volume ? 0xFF : 0x40;
    object->flags |= 0x400;
    object->step = 0;

    key = object->class_data->parts[object->part].key;
    for (i = 0; i < 6; i++) {
        if (key == D_00211490[i].key) {
            settings->kind = &D_00211490[i];
            break;
        }
    }
    if (settings->kind == 0)
        return 0;

    settings->timer = 0;
    InitProxy(&state->proxy, object, 2);
    Register(object, &state->proxy, ProxyFlags(object) | 0x10);
    state->active = 1;
    return 1;
}
