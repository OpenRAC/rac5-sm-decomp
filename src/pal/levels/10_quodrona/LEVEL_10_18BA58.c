/* RAC5 role
 * Symbol: func_18BA58
 * Name: Level10CollapsingPlatform::update
 * Kind: recovered
 * Subsystem: Quodrona / Level objects
 * Confidence: high
 * Behavior: Enables the two levers of the platform while the player stands
 *   in the trigger volume. When one lever has been used it also triggers the
 *   other, starts the fall and removes both items from a list. While falling
 *   it adds gravity each frame, hits every character inside the crush volume
 *   when it passes the crush height, and on landing stops and emits a box
 *   shaped cloud of dust. The collision proxy is refreshed every frame.
 * Evidence: The class name comes from the callback table. func_084D08 is a
 *   point in volume test, func_02BA58 switches a lever, func_084C70 tells if
 *   it was used, func_1194D8 gives the bounds of a rotated box, func_095E10
 *   collects the objects inside those bounds, func_0823F0 and func_0958E0
 *   compute the proxy bounds and insert the proxy into the grid. An unused
 *   local of 16 bytes keeps the frame layout; no instruction touches it.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x18CEC0
 */

/* LEVEL_10.REL:0x18CEC0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 front;
    float w2;
    Vec3 pos;
    float w3;
} Matrix;

typedef struct {
    char pad_00[0xC];
    int proxy_flag0;
    int proxy_flag1;
    int proxy_flag2;
    char pad_18[0x1C];
} Model;

typedef struct Object Object;

typedef struct {
    char pad_00[4];
    Model *models;
    char pad_08[0x18];
    int (*hit)(Object *object, int kind, int damage, Vec3 *from, int a, Object *source, float force);
    char pad_24[0x1B];
    unsigned char kind;
} Info;

typedef struct Proxy Proxy;

struct Proxy {
    Proxy *next;
    char pad_04[0xB];
    unsigned char far;
    Object *owner;
    Proxy **link;
    float fall_speed;
};

typedef struct {
    int pad_00;
    Matrix matrix;
} Volume;

typedef struct {
    char *levers[2];
    Volume *crush_volume;
    Volume *trigger_volume;
    void *items[2];
    char *list;
} Platform;

struct Object {
    Matrix matrix;
    Info *info;
    unsigned char model;
    unsigned char state;
    unsigned char active;
    char pad_47[0xD];
    Platform *platform;
    Proxy *proxy;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float height;
};

typedef struct {
    char pad_00[4];
    Object *object;
} Entry;

typedef struct {
    char pad_00[0x68];
} Grid;

typedef struct {
    Vec3 front;
    float length;
    Vec3 right;
    float width;
    Vec3 up;
    Vec3 pos;
    float angle_min;
    float angle_max;
    void *settings;
} BoxEmitter;

extern Matrix D_0023E540;
extern Vec3 D_0022BEA0;
extern Vec3 D_00220DF8;
extern Grid D_00238AF8[2];
extern Entry **D_00238BC8;
extern int D_0021146C;
extern char D_0039FFE0[];

extern int func_084D08(Volume *volume, Vec3 *point);
extern void func_02BA58(char *object, int enable);
extern int func_084C70(char *object);
extern Object *func_084C50(char *object);
extern void func_1C83F0(char *list, void *needle);
extern void func_1194D8(Vec3 *low, Vec3 *high, const Vec3 *center, Vec3 *half, Vec3 *right, Vec3 *up, Vec3 *front);
extern int func_095E10(Entry **out, Grid *grid, Vec3 *low, Vec3 *high, int mask, int value);
extern void func_102898(int emitter, BoxEmitter *box, int count, float age, float age_step);
extern int func_0823F0(Vec4 *a, Vec4 *b, Object *object);
extern void func_0958E0(Grid *grid, Proxy *proxy, Vec4 *a, Vec4 *b, unsigned int flags);

static inline Matrix *GetPlayer(void)
{
    return &D_0023E540;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Pull(char *lever, Object *source)
{
    Object *object = func_084C50(lever);

    object->info->hit(object, 0, 1, 0, 0, source, 1.0f);
}

static inline unsigned int ProxyFlags(Object *object)
{
    Info *info = object->info;
    Model *model = &info->models[object->model];
    unsigned int base = object->flags & 0x1420;
    unsigned int flags = base | 1;

    if (model->proxy_flag0 != 0)
        flags = base | 0x81;
    if (model->proxy_flag1 != 0)
        flags |= 0x100;
    if (model->proxy_flag2 != 0)
        flags |= 0x200;
    if (info->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline int IsFar(const Vec4 *a, const Vec4 *b)
{
    float x = b->x - a->x;
    float z = b->z - a->z;

    if (x > 8.0f || z > 8.0f)
        return 1;
    return 0;
}

static inline void Unlink(Proxy *proxy)
{
    if (proxy->link != 0) {
        *proxy->link = proxy->next;
        if (proxy->next != 0)
            proxy->next->link = proxy->link;
        proxy->link = 0;
    }
}

static inline void Insert(Proxy *proxy, Vec4 *a, Vec4 *b, unsigned int flags, int far)
{
    Unlink(proxy);
    proxy->far = far;
    func_0958E0(&D_00238AF8[far], proxy, a, b, flags);
}

static inline void UpdateProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 a;
    Vec4 b;

    if (func_0823F0(&a, &b, proxy->owner) != 0) {
        Insert(proxy, &a, &b, flags, IsFar(&a, &b));
    } else {
        Unlink(proxy);
    }
}

static inline Entry **Gather(Vec3 *low, Vec3 *high, int mask, int value)
{
    Entry **list = D_00238BC8;
    Grid *grid = D_00238AF8;

    do {
        list += func_095E10(list, grid, low, high, mask, value);
        grid++;
    } while (grid < D_00238AF8 + 2);
    return list;
}

static inline void Crush(Object *object, Platform *platform)
{
    Vec3 low;
    Vec3 high;
    Vec3 half = D_0022BEA0;
    Vec3 spare; /* unused; the retail frame reserves these 16 bytes */
    Volume *volume = platform->crush_volume;
    Entry **entry;
    Entry **end;
    int found;

    func_1194D8(&low, &high, &D_00220DF8, &half, &volume->matrix.right, &volume->matrix.up, &volume->matrix.front);
    Add(&low, &low, &volume->matrix.pos);
    Add(&high, &high, &volume->matrix.pos);
    found = Gather(&low, &high, 0x129, 0x101) - D_00238BC8;
    entry = D_00238BC8;
    end = entry + found;
    for (; entry != end; entry++) {
        Object *other = (*entry)->object;
        Info *info = other->info;

        if (info->kind == 1 && info->hit != 0 && func_084D08(volume, &other->matrix.pos))
            info->hit(other, 9, 3, &object->matrix.pos, 0, object, 10000.0f);
    }
}

void func_18BA58(Object *object)
{
    Platform *platform = object->platform;
    Proxy *proxy = object->proxy;

    if (func_084D08(platform->trigger_volume, &GetPlayer()->pos)) {
        if (object->active == 0) {
            object->active = 1;
            func_02BA58(platform->levers[0], 1);
            func_02BA58(platform->levers[1], 1);
        }
    } else if (object->active == 1) {
        object->active = 0;
        func_02BA58(platform->levers[0], 0);
        func_02BA58(platform->levers[1], 0);
    }
    switch (object->state) {
    case 0: {
        char *first = platform->levers[0];
        char *second = platform->levers[1];
        int first_done = func_084C70(first);
        int second_done = func_084C70(second);

        if (first_done) {
            if (!second_done)
                Pull(second, object);
        } else if (second_done) {
            Pull(first, object);
        } else {
            break;
        }
        object->state = 1;
        proxy->fall_speed = 0.0f;
        func_1C83F0(platform->list, platform->items[0]);
        func_1C83F0(platform->list, platform->items[1]);
        break;
    }
    case 1: {
        float height;

        proxy->fall_speed -= (0.022222225f * STEP * STEP);
        height = object->height;
        object->height = height + proxy->fall_speed;
        if (object->height <= 2.0f && height > 2.0f)
            Crush(object, platform);
        if (object->height <= 0.0f) {
            BoxEmitter box;

            object->state = 2;
            object->matrix.pos.y -= height;
            box.settings = D_0039FFE0;
            Copy(&box.pos, &object->matrix.pos);
            Copy(&box.front, &object->matrix.front);
            Copy(&box.up, &object->matrix.up);
            Copy(&box.right, &object->matrix.right);
            box.pos.y = box.pos.y + 0.2f + 0.2f;
            box.width = 6.0f;
            box.length = 3.0f;
            box.angle_min = 0.17453294f;
            box.angle_max = 0.34906587f;
            func_102898(D_0021146C, &box, 300, 0.0f, 0.0f);
        } else {
            object->matrix.pos.y += proxy->fall_speed;
        }
        UpdateProxy(proxy, ProxyFlags(object));
        break;
    }
    }
}
