/*
 * LEVEL_05.REL [0x1AF990, 0x1AFB54).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 464 of 452 bytes with 114 differing words. First
 * difference +0x0.
 * Reopen after recovering call scheduling and proxy source live ranges. Similar
 * accepted proxy initializers have distinct class roles.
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
    unsigned int link;
    float duration;
} Settings;

typedef struct Actor Actor;
typedef struct {
    int state;
    unsigned char reserved_04[10];
    unsigned char category;
    unsigned char far;
    Actor *owner;
    int link;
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
extern void func_092C68(Pool *, Proxy *, Vec4 *, Vec4 *, unsigned int);
extern void func_1B0170(Actor *, int);

static __inline__ int rebase(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = (unsigned int)(D_001F5E14 + *slot);
    return 1;
}

int func_1AF990(Actor *actor)
{
    Settings *settings = actor->settings;
    Proxy *proxy = actor->proxy;
    ModelEntry *entry;
    unsigned int original_flags;
    unsigned int flags;
    unsigned int base_flags;
    Vec4 start, end;
    int far;

    if (actor->state < 2 && !rebase(&settings->link))
        return 0;
    settings->duration = 1.0f / (settings->duration * 30.0f);
    memset(proxy, 0, 0x18);
    proxy->owner = actor;
    proxy->category = 2;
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

    if (func_07F460(&start, &end, actor) != 0) {
        far = end.x - start.x > 8.0f || end.z - start.z > 8.0f;
        proxy->far = far;
        func_092C68(&D_0021B3F8[far], proxy, &start, &end, flags);
    }

    actor->second_limit = 0x2D;
    actor->first_limit = 0x2D;
    func_1B0170(actor, actor->state == 0);
    return 1;
}
