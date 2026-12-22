/* RAC5 role
 * Symbol: func_19C2A0
 * Name: Mungo::activate
 * Kind: descriptive
 * Subsystem: Boss / Mungo
 * Confidence: high
 * Behavior: Activate callback of the boss. It returns -1 when the level flag
 *   0x7F says the boss is already done, and 0 when one of three required
 *   objects is missing. Otherwise it turns the stored offsets of its other
 *   objects into pointers, creates two rows of six parts, sets its size and
 *   response values and its update function, and enters its collision proxy in
 *   one of two grids. The number of tries selects one of four factors for its
 *   health.
 * Evidence: The class callback name Mungo::activate is recorded for this
 *   address. The reference and proxy helpers are the same as in
 *   LEVEL_03_16DB28 and LEVEL_03_179B80. The reading of D_002216EC as a try
 *   counter is inferred from its three limits and the factor table.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x19C2A0; one complete USA placement
 */

/* LEVEL_03.REL:0x19C2A0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;

typedef struct {
    char pad_00[0x24];
    unsigned int signature;
    char pad_28[0x1C];
} MobyClass;

typedef struct {
    char pad_00[0x34];
    MobyClass *classes;
    unsigned int count;
} ClassTable;

typedef struct {
    char pad_00[0xC];
    float height;
    char pad_10[4];
    float radius;
} Shape;

typedef struct {
    char pad_00[4];
    Shape *shape;
} Body;

typedef struct {
    char pad_00[0xC];
    Body *body;
    void *part_10;
    void *part_14;
    char pad_18[0xC];
    float field_24;
    float response;
    char pad_2C[8];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char category;
} Model;

typedef struct {
    char pad_00[0xDC];
    void (*update)(Object *);
} Pose;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    Object *owner;
    char pad_08[0x10];
} Proxy;

typedef struct {
    char pad_00[8];
    unsigned short flags;
    char pad_0A[6];
} PoolEntry;

typedef struct {
    char pad_00[0x64];
    PoolEntry *entries;
} Pool;

typedef struct {
    float value;
} FloatRecord;

typedef struct {
    unsigned int value;
} WordRecord;

typedef struct {
    char pad_00[0xC];
    int field_0C;
    char pad_10[0x1C];
    Object *reference_2C;
    char pad_30[0xC];
    int field_3C;
    char pad_40[0xC];
    float health;
    char parts_50[0x29];
    unsigned char field_79;
    char pad_7A[2];
    Object *reference_7C;
    Object *reference_80;
    Object *reference_84;
    Object *reference_88;
    Object *reference_8C;
    char pad_90[0x10];
    unsigned char field_A0;
    unsigned char tries;
    char pad_A2[2];
    Object *reference_A4;
    Object *reference_A8;
    Object *reference_AC;
    char pad_B0[4];
    Object *reference_B4;
    Object *references_B8[10];
    Object *left[6];
    Object *right[6];
    Object *left_goals[6];
    Object *right_goals[6];
    char pad_140[4];
    Object *reference_144;
} State;

struct Object {
    char pad_00[0x30];
    Vec4 position;
    Model *model;
    unsigned char model_index;
    char pad_45;
    unsigned char state_46;
    char pad_47;
    Pose *pose;
    char pad_4C[8];
    State *state;
    Proxy *proxy;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xE];
    unsigned char field_76;
    char pad_77;
    unsigned int field_78;
};

extern unsigned char D_0020E7EC;
extern ClassTable *D_0021F410;
extern unsigned int D_0021F414;
extern FloatRecord D_002216DC;
extern FloatRecord D_002216E0;
extern FloatRecord D_002216E4;
extern WordRecord D_002216EC;
extern WordRecord D_002216F0;
extern Vec4 D_00230CC0[4];
extern const char D_0023F308[];
extern const char D_0023F318[];
extern const char D_0023F320[];
extern float D_0023F7C8[4];
extern Pool D_0024A578[2];
extern float D_003B1FD0;

extern void *memset(void *to, int value, unsigned int size);
extern int func_0272E8(int index, int value);
extern int func_028170(void);
extern int func_02F6C0(void *parts, Object *object);
extern Object *func_07C350(MobyClass *mobyClass, unsigned int key, Vec4 *matrix, int alpha);
extern int func_081B70(Vec4 *low, Vec4 *high, Object *object);
extern void func_094EA0(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern unsigned int func_10D110(const char *name);
extern void func_1A0B40(Object *object);

static __inline__ int Resolve(Object **reference)
{
    if (*reference == 0)
        return 0;
    *reference = (Object *)(D_0021F414 + (unsigned int)*reference);
    return 1;
}

static __inline__ int ResolveActive(Object **reference)
{
    Object *object;

    if (*reference == 0)
        return 0;
    object = (Object *)(D_0021F414 + (unsigned int)*reference);
    if (object->model == 0) {
        *reference = 0;
        return 0;
    }
    *reference = object;
    return 1;
}

static __inline__ MobyClass *FindClass(unsigned int signature)
{
    unsigned int i;

    for (i = 0; i < D_0021F410->count; i++) {
        if (D_0021F410->classes[i].signature == signature)
            return &D_0021F410->classes[i];
    }
    return 0;
}

static __inline__ Object *Spawn(unsigned int signature, unsigned int key, Vec4 *matrix, int alpha)
{
    MobyClass *mobyClass = FindClass(signature);

    if (mobyClass == 0)
        return 0;
    return func_07C350(mobyClass, key, matrix, alpha);
}

static __inline__ int IsLarge(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ unsigned int ProxyFlags(const Model *model, unsigned int index, unsigned int flags)
{
    const ModelEntry *entry = &model->entries[index];
    unsigned int base = flags & 0x1420;
    unsigned int alternative = base | 1;
    unsigned int result = base | 0x81;

    if (!entry->body)
        result = alternative;
    if (entry->part_10)
        result |= 0x100;
    if (entry->part_14)
        result |= 0x200;
    if (model->category == 1)
        result |= 0x800;
    if ((flags >> 3) & 1)
        result |= 0x400;
    return result | 0x1000;
}

static __inline__ void InsertProxy(Proxy *proxy, Object *object)
{
    Vec4 low;
    Vec4 high;
    unsigned int flags;

    memset(proxy, 0, sizeof(*proxy));
    proxy->kind = 2;
    proxy->handle = 0xFFFF;
    proxy->owner = object;
    flags = ProxyFlags(object->model, object->model_index, object->flags);
    if (func_081B70(&low, &high, object)) {
        int pool = IsLarge(&low, &high);

        proxy->pool = pool;
        func_094EA0(&D_0024A578[pool], proxy, &low, &high, flags);
    }
}

static __inline__ void MarkProxy(const Proxy *proxy)
{
    if (proxy->handle != 0xFFFF) {
        PoolEntry *entry = D_0024A578[proxy->pool].entries;

        entry += proxy->handle;
        entry->flags |= 0x10;
    }
}

int func_19C2A0(Object *object)
{
    State *state = object->state;
    Proxy *proxy;
    unsigned int i;
    unsigned int j;

    if (func_0272E8(0x7F, 0xFF))
        return -1;
    if (func_028170()) {
        D_002216DC.value = D_002216E4.value;
        if (D_0020E7EC)
            D_002216E0.value = D_002216E4.value;
    }
    Resolve(&state->reference_7C);
    Resolve(&state->reference_2C);
    Resolve(&state->reference_80);
    for (i = 0; i < 10; i++) {
        if (!Resolve(&state->references_B8[i]))
            break;
    }
    ResolveActive(&state->reference_84);
    ResolveActive(&state->reference_88);
    ResolveActive(&state->reference_B4);
    ResolveActive(&state->reference_144);
    ResolveActive(&state->reference_8C);
    if (!ResolveActive(&state->reference_A8) || !ResolveActive(&state->reference_AC) ||
        !ResolveActive(&state->reference_A4))
        return 0;
    func_02F6C0(state->parts_50, object);
    for (j = 0; j < 6; j++) {
        state->left[j] = Spawn(func_10D110(D_0023F308), func_10D110(D_0023F318), D_00230CC0, 0xFF);
        Resolve(&state->left_goals[j]);
        state->right[j] = Spawn(func_10D110(D_0023F308), func_10D110(D_0023F318), D_00230CC0, 0xFF);
        Resolve(&state->right_goals[j]);
    }
    state->field_3C = 0;
    state->field_79 = 3;
    state->field_A0 = 0;
    state->reference_80->position.y -= 10.0f;
    state->field_0C = 0;
    D_002216F0.value = func_10D110(D_0023F320);
    object->pose->update = func_1A0B40;
    object->field_76 = 0x28;
    object->flags |= 0x20;
    object->field_78 = (object->field_78 & 0xFFF0FFFF) | 0x20000;
    object->model->entries[object->model_index].response = 3.0f;
    object->state_46 = 0;
    object->flags |= 0x4000000;
    object->model->entries[object->model_index].body->shape->radius = 2.75f;
    object->model->entries[object->model_index].body->shape->height = 0.5f;
    object->model->entries[object->model_index].field_24 = 8.5f;
    proxy = object->proxy;
    InsertProxy(proxy, object);
    MarkProxy(proxy);
    if (D_002216EC.value >= 7)
        state->tries = 0;
    else if (D_002216EC.value >= 5)
        state->tries = 1;
    else if (D_002216EC.value >= 3)
        state->tries = 2;
    else
        state->tries = 3;
    D_002216E0.value = D_002216DC.value * D_0023F7C8[state->tries];
    state->health = D_002216E0.value;
    D_003B1FD0 = 1.0f / D_002216E0.value;
    return 1;
}
