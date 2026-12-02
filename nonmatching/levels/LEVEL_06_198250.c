/*
 * LEVEL_06.REL [0x198250, 0x19842C).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 456 of 476 bytes with 114 differing words. First
 * difference +0x0.
 * Reopen on keeping the registration fallback indirect and on the original memset
 * location, then resolve corresponding local bindings.
 */
typedef struct Actor Actor;

typedef union {
    unsigned int offset;
    Actor *actor;
    void *data;
} Link;

typedef struct {
    Link owner;
    Link config;
    Link manager;
    Link extra;
} Settings;

typedef struct {
    unsigned short pool_slot;
    unsigned char kind;
    unsigned char reserved_03;
    Actor *actor;
    unsigned char reserved_08[0x20];
    int enabled;
    int pending;
    unsigned char reserved_30[8];
    unsigned char room;
    unsigned char reserved_39[3];
} Work;

typedef struct {
    unsigned char reserved_00[0xDC];
    void (*callback)(Actor *);
} Model;

typedef struct {
    unsigned char reserved_00[0x60];
    unsigned char count;
} ManagerWork;

struct Actor {
    unsigned char reserved_00[0x40];
    void *definition;
    unsigned char reserved_44[2];
    unsigned char mode;
    unsigned char reserved_47;
    Model *model;
    unsigned char reserved_4C[8];
    Settings *settings;
    void *work;
    unsigned char reserved_5C[8];
    unsigned int flags;
    unsigned char reserved_68[0xE];
    unsigned char radius;
    unsigned char extent;
    unsigned int placement;
};

extern unsigned char *D_001F5994;
extern void *memset(void *, int, unsigned int);
extern void func_199748(Actor *);
extern void func_199BF8(char *);
extern void func_15EB70(char *, char *, int);

static inline int rebase_actor(Link *link)
{
    Actor *target;

    if (link->offset == 0)
        return 0;
    target = (Actor *)(D_001F5994 + link->offset);
    if (target->definition == 0) {
        link->actor = 0;
        return 0;
    }
    link->actor = target;
    return 1;
}

static inline void attach_manager(Actor *actor, Link *link, void (*fallback)(char *))
{
    if (rebase_actor(link)) {
        Actor *manager = link->actor;
        ManagerWork *work = manager->work;

        if (work->count < 12)
            func_15EB70((char *)manager, (char *)actor, (int)fallback);
    } else if (fallback != 0) {
        fallback((char *)actor);
    }
}

int func_198250(Actor *actor)
{
    Work *work = actor->work;
    Settings *settings = actor->settings;

    memset(work, 0, sizeof(*work));
    actor->model->callback = func_199748;
    actor->flags |= 0x1000;
    if (!rebase_actor(&settings->owner))
        return 0;
    if (settings->config.offset == 0)
        return 0;
    settings->config.data = D_001F5994 + settings->config.offset;
    if (settings->manager.offset != 0) {
        attach_manager(actor, &settings->manager, func_199BF8);
        actor->flags &= ~(0x20u | 0x10u);
    }
    rebase_actor(&settings->extra);
    actor->placement = (actor->placement & 0xFFF0FFFFu) | 0x20000;
    actor->radius = 0x20;
    actor->extent = 0x20;
    actor->mode = 0;
    work->pool_slot = 0xFFFF;
    work->kind = 2;
    work->actor = actor;
    work->enabled = 1;
    work->room = 0;
    work->pending = 0;
    return 1;
}
