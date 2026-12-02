/*
 * LEVEL_06.REL [0x14CBE0, 0x14CE20).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 588 of 576 bytes with 143 differing words. First
 * difference +0x4.
 * Reopen on slot-claim scheduling and live arguments at the model call. The strict
 * resolver must also bind the same roles in both modules.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char reserved_00[12];
    int flag_a;
    int flag_b;
    int flag_c;
    unsigned char reserved_18[0x10];
    float scale;
    unsigned char reserved_2C[8];
} ModelEntry;

typedef struct {
    unsigned char reserved_00[4];
    ModelEntry *entries;
    unsigned char reserved_08[0x37];
    unsigned char variant;
} Model;

typedef struct {
    unsigned char reserved_00[0x2C];
    unsigned int owner;
    unsigned int anchor;
    unsigned char reserved_34[10];
    unsigned char slot;
    unsigned char reserved_3F[0x1D];
    float timer;
} Settings;

typedef struct Actor Actor;
typedef struct {
    int state;
    unsigned char reserved_04[10];
    unsigned char category;
    unsigned char far;
    Actor *owner;
    int link;
    int contact;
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
    unsigned char reserved_68[16];
    unsigned int placement_flags;
};

extern unsigned char *D_001F5994;
extern Pool D_0021C478[];
extern int func_07B530(void *, void *, void *);
extern void func_08E1C0(Pool *, Proxy *, Vec4 *, Vec4 *, unsigned int);
extern int func_02DCB0(void *);
extern int func_15BD78(void *, void *, int, float, float);

static __inline__ int rebase(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = (unsigned int)(D_001F5994 + *slot);
    return 1;
}

static __inline__ int rebase_live_actor(unsigned int *slot)
{
    unsigned char *target;

    if (*slot == 0)
        return 0;
    target = D_001F5994 + *slot;
    if (*(void **)(target + 0x40) == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)target;
    return 1;
}

int func_14CBE0(Actor *actor)
{
    Settings *settings = actor->settings;
    Proxy *proxy;
    ModelEntry *entry;
    unsigned int original_flags;
    unsigned int flags;
    unsigned int base_flags;
    Vec4 start, end;
    int far;

    actor->flags |= 0x1000;
    if (actor->state >= 2)
        return 0;
    if (!rebase_live_actor(&settings->owner))
        return 0;
    settings->slot = func_15BD78((void *)settings->owner, actor, (int)settings, 0.5f, 0.75f);
    if (!rebase(&settings->anchor))
        return 0;

    func_02DCB0(settings);
    actor->model->entries[actor->model_index].scale = 1.0f;
    proxy = actor->proxy;
    proxy->category = 2;
    proxy->owner = actor;
    proxy->link = 0;
    proxy->state = 0;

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

    flags |= 0x10;
    if (func_07B530(&start, &end, actor) != 0) {
        far = end.x - start.x > 8.0f || end.z - start.z > 8.0f;
        proxy->far = far;
        func_08E1C0(&D_0021C478[far], proxy, &start, &end, flags);
    }

    settings->timer = 10.0f;
    proxy->contact = 0;
    actor->placement_flags = (actor->placement_flags & 0xFFF0FFFFu) | 0x20000u;
    return 1;
}
