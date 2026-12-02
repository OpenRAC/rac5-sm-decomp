/*
 * LEVEL_05.REL [0x180E60, 0x1810DC).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 644 of 636 bytes with 157 differing words. First
 * difference +0x0.
 * Reopen on the vector lifetimes, branch layout and displaced memset call.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char reserved_00[12];
    int flag_a;
    int flag_b;
    int flag_c;
    unsigned char reserved_18[0x34 - 0x18];
} ModelEntry;

typedef struct {
    unsigned char reserved_00[4];
    ModelEntry *entries;
    unsigned char reserved_08[0x37];
    unsigned char variant;
} Model;

typedef struct {
    unsigned int path;
    unsigned int first_anchor;
    unsigned int second_anchor;
    unsigned int first_point;
    unsigned int second_point;
} Settings;

typedef struct Actor Actor;
typedef struct {
    unsigned short slot;
    unsigned char category;
    unsigned char far;
    Actor *owner;
    float position[3];
    unsigned char active;
} Proxy;

typedef struct {
    unsigned char storage[0x68];
} Pool;

struct Actor {
    unsigned char reserved_00[0x40];
    Model *model;
    unsigned char model_index;
    unsigned char state;
    unsigned char reserved_46[14];
    Settings *settings;
    Proxy *proxy;
    unsigned char reserved_5C[8];
    unsigned int flags;
    unsigned char reserved_68[14];
    unsigned char first_limit;
    unsigned char second_limit;
};

extern unsigned char *D_001F5E14;
extern Pool D_0021B3F8[];
extern void *memset(void *destination, int fill, unsigned int size);
extern int func_07F460(void *, void *, void *);
extern void func_092968(Pool *, Proxy *, Vec4 *, Vec4 *, unsigned int);

static __inline__ int rebase(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = (unsigned int)(D_001F5E14 + *slot);
    return 1;
}

static __inline__ int rebase_live_actor(unsigned int *slot)
{
    unsigned char *target;

    if (*slot == 0)
        return 0;
    target = D_001F5E14 + *slot;
    if (*(void **)(target + 0x40) == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)target;
    return 1;
}

int func_180E60(Actor *actor)
{
    Settings *settings = actor->settings;
    Proxy *proxy = actor->proxy;
    ModelEntry *entry;
    unsigned int original_flags;
    unsigned int flags;
    unsigned int base_flags;
    Vec4 start, end;
    float *position;
    int far;

    if (!rebase(&settings->path))
        return 0;
    if (!rebase_live_actor(&settings->first_anchor))
        return 0;
    if (!rebase_live_actor(&settings->second_anchor))
        return 0;
    if (!rebase(&settings->first_point))
        return 0;
    if (!rebase(&settings->second_point))
        return 0;

    memset(proxy, 0, 0x18);
    proxy->category = 2;
    proxy->slot = 0xFFFF;
    proxy->owner = actor;
    original_flags = actor->flags;
    base_flags = original_flags & 0x1420;
    entry = &actor->model->entries[actor->model_index];
    flags = base_flags | 1;
    if (entry->flag_a != 0)
        flags = base_flags | 0x81;
    if (entry->flag_b != 0)
        flags |= 0x100;
    if (entry->flag_c != 0)
        flags |= 0x200;
    if (actor->model->variant == 1)
        flags |= 0x800;
    if (original_flags & 8)
        flags |= 0x400;

    flags |= 0x1000;
    if (func_07F460(&start, &end, actor) != 0) {
        far = end.x - start.x > 8.0f || end.z - start.z > 8.0f;
        proxy->far = far;
        func_092968(&D_0021B3F8[far], proxy, &start, &end, flags);
    }

    position = (float *)(*(unsigned char **)(settings->path + 4) + 0x10);
    proxy->position[0] = position[0];
    proxy->position[1] = position[1];
    proxy->position[2] = position[2];
    proxy->active = 1;
    return 1;
}
