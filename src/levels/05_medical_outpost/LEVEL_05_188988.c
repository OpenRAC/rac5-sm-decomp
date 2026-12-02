/* Initialize the platform after rebasing its configuration links. */

typedef struct {
    unsigned char reserved_00[0x40];
    void *type;
    unsigned char reserved_44[0x20];
    unsigned int flags;
} LinkedActor;

typedef struct {
    unsigned int base[6];
    unsigned int links[2];
    unsigned int movement;
    unsigned int optional;
    unsigned int waypoints[3];
    unsigned char reserved_34[4];
    unsigned int controller;
} Settings;

typedef struct Actor Actor;
typedef struct {
    unsigned char reserved_00[0xDC];
    void (*update)(Actor *);
} Model;

struct Actor {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char reserved_46[2];
    Model *model;
    unsigned char reserved_4C[8];
    Settings *settings;
    void *work;
    unsigned char reserved_5C[8];
    unsigned int flags;
};

extern unsigned int D_001F77FC;
extern unsigned int D_001F7800;
extern unsigned char *D_001F5E14;
extern unsigned char *D_001E332C;
extern void func_18A238(Actor *actor);
extern void *memset(void *destination, int value, unsigned int count);

static __inline__ int rebase(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = (unsigned int)(D_001F5E14 + *slot);
    return 1;
}

static __inline__ int rebase_live_actor(unsigned int *slot)
{
    LinkedActor *actor;

    if (*slot == 0)
        return 0;
    actor = (LinkedActor *)(D_001F5E14 + *slot);
    if (actor->type == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)actor;
    return 1;
}

static __inline__ int rebase_enabled_actor(unsigned int *slot)
{
    LinkedActor *actor;

    if (*slot == 0)
        return 0;
    actor = (LinkedActor *)(D_001F5E14 + *slot);
    if (actor->type == 0 || !(actor->flags & 1)) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)actor;
    return 1;
}

int func_188988(Actor *actor)
{
    Settings *settings = actor->settings;
    void *work = actor->work;
    unsigned int i;

    for (i = 0; i < D_001F77FC; ++i) {
        if (!rebase_live_actor(&settings->base[i]))
            return 0;
        if (i < D_001F7800 && rebase_enabled_actor(&settings->links[i])) {
            ((LinkedActor *)settings->links[i])->flags |= 0x10;
            ((LinkedActor *)settings->links[i])->flags |= 0x20;
        }
    }

    if (!rebase_live_actor(&settings->controller))
        return 0;
    if (!rebase(&settings->movement))
        return 0;
    rebase(&settings->optional);
    for (i = 0; i < 3; ++i) {
        if (!rebase(&settings->waypoints[i]))
            return 0;
    }

    memset(work, 0, 0x44);
    if (D_001E332C[0x10513] && D_001E332C[0x10512] >= 5) {
        actor->state = 4;
        return 1;
    }
    actor->model->update = func_18A238;
    actor->flags |= 0x20;
    return 1;
}
