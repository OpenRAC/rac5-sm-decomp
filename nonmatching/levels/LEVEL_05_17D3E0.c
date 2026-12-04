/* USA LEVEL_05 0x17D3E0, pinned / gnu-ee-trial, -O2 -G0.
 * 908/912 linked bytes and 212 differing words, first at entry.
 * Recover the registry scan and initializer control flow before scheduling calls. */

typedef struct Object Object;

typedef struct {
    char pad00[0x40];
    void *model;
} SimpleObject;

typedef struct {
    SimpleObject *first;
    unsigned int offset_04;
    unsigned int object_id;
    unsigned int offset_0c;
    SimpleObject *second;
    SimpleObject *third;
    unsigned int offset_18;
    unsigned int offset_1c;
    unsigned int offset_20;
    SimpleObject *parts[3];
    void *pool_owner;
} Config;

struct Object {
    char pad00[0x54];
    Config *config;
    void *state;
};

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} ClassEntry;

typedef struct {
    char pad00[0x34];
    ClassEntry *entries;
    unsigned int count;
} Registry;

extern unsigned char D_001E54EC;
extern unsigned int D_001F5E14;
extern Registry *D_001F5E10;
extern Object *D_001F7694;
extern float D_001F7698;
extern float D_001F769C;
extern int D_001F76A8;
extern int D_001F76AC;
extern unsigned int D_001F76B0;
extern ClassEntry *D_003829D0;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern float g_RENDEREFFECT_SWIRLY_InnerRadius;

extern void func_081F90(void *owner);
extern void *memset(void *dest, int value, unsigned int len);
extern void func_0036E8(int first, int second, float x, float y);
extern void func_02A888(int id, int enable);
extern int func_1259E0(unsigned int id);

static inline int relocate(unsigned int *offset)
{
    if (*offset == 0) {
        return 0;
    }
    *offset += D_001F5E14;
    return 1;
}

static inline int resolve(SimpleObject **slot)
{
    SimpleObject *ref = *slot;
    if (ref != 0) {
        ref = (SimpleObject *)((unsigned int)ref + D_001F5E14);
        if (ref->model != 0) {
            *slot = ref;
            return 1;
        }
        *slot = 0;
    }
    return 0;
}

int func_17D3E0(Object *object)
{
    Config *config = object->config;
    void *state = object->state;
    ClassEntry *entry = 0;
    unsigned int i;

    if (D_001E54EC != 0) {
        if (D_001F7694 != 0) {
            return 0;
        }
        D_001F7694 = object;
    }
    if (!relocate(&config->offset_04) || !relocate(&config->offset_0c) ||
        !relocate(&config->object_id) || !resolve(&config->first) ||
        !resolve(&config->second) || !resolve(&config->third) ||
        !relocate(&config->offset_18) || !relocate(&config->offset_1c) ||
        !relocate(&config->offset_20)) {
        return 0;
    }
    for (i = 0; i < 3; ++i) {
        if (!resolve(&config->parts[i])) {
            return 0;
        }
    }
    if (config->pool_owner == 0) {
        return 0;
    }

    config->pool_owner = (void *)((unsigned int)config->pool_owner + D_001F5E14);
    func_081F90(config->pool_owner);
    memset(state, 0, 0x14U);
    if (D_001E54EC != 0) {
        g_RENDEREFFECT_SWIRLY_Active = 1;
    }
    g_RENDEREFFECT_SWIRLY_InnerRadius = D_001F7698;
    for (i = 0; i < D_001F5E10->count; ++i) {
        if (D_001F5E10->entries[i].key == 0x9F59DC34U) {
            entry = &D_001F5E10->entries[i];
            break;
        }
    }
    D_003829D0 = entry;
    if (!D_001F76B0) {
        D_001F76B0 = 0;
    }
    func_0036E8(12, 3, D_001F769C, 1.0f);
    func_02A888(config->object_id, 1);
    D_001F76A8 = func_1259E0(0xFC17ADFFU);
    D_001F76AC = func_1259E0(0x61D218C8U);
    return 1;
}
