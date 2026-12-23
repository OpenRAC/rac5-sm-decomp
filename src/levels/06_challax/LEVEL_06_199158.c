/* RAC5 role
 * Symbol: func_199158
 * Name: SetSentryTurretState
 * Kind: descriptive
 * Subsystem: Level 06 / SentryTurret01
 * Confidence: high
 * Behavior: Changes the state of a sentry turret and does the entry work of
 *   the new state. State 2 takes a slot of its controller and registers the
 *   collision proxy, state 3 starts the resting animation, state 4 stops the
 *   voice and creates two pairs of particles at fixed offsets, state 5 starts
 *   an animation, refiles the proxy and creates a second object 0.75 units
 *   above, and state 6 starts one more animation. Without the class record of
 *   the second object, state 5 continues with state 3.
 * Evidence: LEVEL_06:0x198250 installs LEVEL_06:0x199BF8 as the turret
 *   callback, which calls this body with state 2. func_07B530 and func_08DEC0
 *   file the proxy, func_08E4A8 removes it, func_076908 starts an animation,
 *   func_0E3410 creates particles and func_076150 creates an object from a
 *   class record found in D_001F5990. The class of the created object is known
 *   by its number only.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x199158; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x199158 */
typedef struct Obj Obj;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Rec;

typedef struct {
    char pad00[4];
    Rec *recs;
    char pad08[0x37];
    unsigned char mode;
} Type;

typedef struct {
    unsigned short index;
    unsigned char unk_02;
    unsigned char far;
    Obj *owner;
} Proxy;

typedef struct {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} Slot;

typedef struct {
    char pad00[0x58];
    Slot *slots;
} Owner;

typedef struct {
    Owner *owner;
} Config;

typedef struct {
    Proxy proxy;
    float value_08;
    float value_0C;
    Matrix *spawned;
    unsigned char slot;
    unsigned char b15;
    char pad16[2];
    void *particles[2][2];
    char pad28[0xC];
    void *voice;
    unsigned char open;
    unsigned char started;
} State;

typedef union {
    unsigned int all;
    struct {
        unsigned int mode : 3;
        unsigned int bit3 : 1;
        unsigned int bits4 : 6;
        unsigned int bit10 : 1;
        unsigned int bit11 : 1;
        unsigned int bits12 : 20;
    } b;
} Flags;

struct Obj {
    Matrix transform;
    Type *type;
    unsigned char variant;
    unsigned char state;
    unsigned char b46;
    char pad47[0xD];
    Config *config;
    State *data;
    char pad5C[8];
    Flags flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad[0x68];
} Grid;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct {
    float values[4];
} Particles;

extern Table *D_001F5990;
extern const Vec3 D_002141A0;
extern const Vec3 D_002141B0;
extern const Particles D_00214250;
extern Grid D_0021C478[];

extern int func_15BD78(Owner *owner, Obj *object, int extra, float a, float b);
extern int func_07B530(Vec4 *a, Vec4 *b, Obj *o);
extern void func_08E4A8(Grid *grid, unsigned int index);
extern void func_08DEC0(Grid *grid, Proxy *proxy, Vec4 *a, Vec4 *b, unsigned int flags);
extern void func_076908(Obj *o, unsigned int animation, float blend, int c, int d, float start);
extern void func_07A718(void *voice);
extern void func_11C388(Vec3 *out, const Matrix *matrix, const Vec3 *v);
extern unsigned int func_0E3410(void **out, const Particles *settings, const Vec3 *position);
extern Matrix *func_076150(Entry *entry, unsigned int id, Matrix *matrix, int flags);

static __inline__ unsigned int ProxyFlags(Obj *o)
{
    Type *type = o->type;
    Rec *rec = &type->recs[o->variant];
    unsigned int base = o->flags.all & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (rec->w0C == 0)
        fl = alt;
    if (rec->w10 != 0)
        fl |= 0x100;
    if (rec->w14 != 0)
        fl |= 0x200;
    if (type->mode == 1)
        fl |= 0x800;
    if (o->flags.b.bit3)
        fl |= 0x400;
    return fl;
}

static __inline__ int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Release(Grid *grid, Proxy *proxy)
{
    if (proxy->index != 0xFFFF) {
        func_08E4A8(grid, proxy->index);
        proxy->index = 0xFFFF;
    }
}

static __inline__ void AddProxy(Proxy *proxy, Obj *o, unsigned int flags)
{
    Vec4 a;
    Vec4 b;

    if (func_07B530(&a, &b, o) != 0) {
        int far = IsFar(&a, &b);

        proxy->far = far;
        func_08DEC0(&D_0021C478[far], proxy, &a, &b, flags);
    }
}

static __inline__ void UpdateProxy(Proxy *proxy, Obj *o, unsigned int flags)
{
    Vec4 a;
    Vec4 b;

    if (func_07B530(&a, &b, o) != 0) {
        int far = IsFar(&a, &b);

        Release(&D_0021C478[proxy->far], proxy);
        proxy->far = far;
        func_08DEC0(&D_0021C478[far], proxy, &a, &b, flags);
    } else {
        Release(&D_0021C478[proxy->far], proxy);
    }
}

static __inline__ void Register(Obj *object)
{
    State *data = object->data;

    AddProxy(&data->proxy, data->proxy.owner, ProxyFlags(object) | 0x10);
    data->started = 1;
}

static __inline__ void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

static __inline__ Entry *FindEntry(unsigned int id)
{
    Table *table = D_001F5990;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

static __inline__ Matrix *SpawnAbove(Obj *object, float height)
{
    Matrix matrix;
    Entry *entry;

    CopyMatrix(&matrix, &object->transform);
    matrix.position.y += height;
    entry = FindEntry(0x69657FF4);
    if (entry == 0)
        return 0;
    return func_076150(entry, 0xF8946D98, &matrix, 0xFF);
}

static __inline__ void MarkSlot(Owner *owner, unsigned char index)
{
    Slot *slot = owner->slots + index;

    slot->flags |= 4;
}

static __inline__ void Emit(Obj *object, State *data, int side, const Vec3 *offset)
{
    Vec3 position;

    position.x = offset->x;
    position.y = offset->y;
    position.z = offset->z;
    func_11C388(&position, &object->transform, &position);
    func_0E3410(data->particles[side], &D_00214250, &position);
}

void func_199158(Obj *object, unsigned char state)
{
    Config *config = object->config;
    State *data = object->data;

    switch (state) {
    case 1:
        break;
    case 2:
        data->slot = func_15BD78(config->owner, object, 0, 1.0f, 1.5f);
        MarkSlot(config->owner, data->slot);
        object->flags.b.bit11 = 0;
        object->flags.b.bit10 = 0;
        Register(object);
        break;
    case 3:
        if (data->open)
            func_076908(object, 3, 0.125f, 0, 1, 0.0f);
        else
            func_076908(object, 1, 0.125f, 0, 1, 0.0f);
        object->b46 = 0;
        data->b15 = 0;
        break;
    case 4:
        if (data->voice) {
            func_07A718(data->voice);
            data->voice = 0;
        }
        object->flags.b.bit11 = 1;
        object->timer = 0.0f;
        Emit(object, data, 0, &D_002141A0);
        Emit(object, data, 1, &D_002141B0);
        break;
    case 5: {
        Matrix *spawned;

        object->flags.b.bit11 = 0;
        func_076908(object, 2, 0.125f, 0, 1, 0.0f);
        UpdateProxy(&data->proxy, data->proxy.owner, ProxyFlags(object) | 0x10);
        spawned = SpawnAbove(object, 0.75f);
        if (spawned) {
            data->open = 1;
            data->spawned = spawned;
            data->value_08 = 0.001f;
            data->value_0C = 0.001f;
        } else {
            func_199158(object, 3);
        }
        break;
    }
    case 6:
        object->flags.b.bit11 = 0;
        func_076908(object, 4, 0.125f, 0, 1, 0.0f);
        break;
    }
    object->state = state;
}
