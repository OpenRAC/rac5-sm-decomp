/* RAC5 role
 * Symbol: func_19B438
 * Name: ActivateHeavyTorso
 * Kind: descriptive
 * Subsystem: Enemies / Heavy torso
 * Confidence: high
 * Behavior: Activation of a HeavyTorso01 actor. Clears its 0x98-byte state,
 *   turns the stored references of its settings into addresses and returns 0
 *   when the path or the arena actor is missing. Joins its controller actor
 *   with func_19D7D8 as callback, or calls that callback when the controller
 *   cannot be resolved; without a controller it claims a slot of the arena.
 *   Starts its animation player and sets two callbacks on it, resets the model
 *   scale and tint, enters the mode stored in the actor, reads one value of
 *   the difficulty table D_00263A80 for the current level, and files its
 *   bounds in the collision grid. Returns 1.
 * Evidence: The class callback table names HeavyTorso01::activate.
 *   func_188C70 adds a member and its callback to a controller, func_183368
 *   claims one of twelve slots, and func_09D490 files a node in a grid of
 *   D_0027E978. The table index uses D_00264470 minus one and the result of
 *   func_0288B8, as other tuning lookups. The names path, event and arena are
 *   taken from their use here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19B438; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x19B438 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Actor Actor;

typedef struct {
    char pad00[8];
    char **mesh;
    int option0C;
    int option10;
    int option14;
    char pad18[0x10];
    float scale;
    char pad2C[8];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char far;
    Actor *owner;
    struct Proxy *prev;
} Proxy;

typedef struct {
    char pad00[0x44];
} Joint;

typedef struct {
    Proxy proxy;
    char pad18[0x10];
    float range;
    char pad2C[0xC];
    Joint joint;
    char record[0x16];
    unsigned char slot;
    char pad93;
    unsigned char alarm;
    char pad95[3];
} State;

typedef struct {
    char pad00[0x2C];
    Actor *arena;
    char *path;
    char pad34[8];
    char *event;
    char pad40[4];
    Actor *controller;
    char *link48;
    char *link4C;
} Settings;

typedef struct {
    char *root;
    char pad04[0xA8];
    char player[0x30];
    void (*finished)(Actor *actor);
    void (*rotate)(Actor *actor);
} Animation;

struct Actor {
    char pad00[0x40];
    Model *model;
    unsigned char model_index;
    unsigned char mode;
    char pad46[2];
    Animation *animation;
    char pad4C[8];
    Settings *settings;
    State *state;
    char pad5C[8];
    int flags;
    char pad68[0xE];
    unsigned char shade;
    unsigned char light;
    unsigned int options;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern char *D_0024FC54;
extern int D_00264470;
extern struct {
    float values[1][4][4];
} D_00263A80;
extern Pool D_0027E978[];

extern void *memset(void *p, int c, unsigned int n);
extern int func_0288B8(void);
extern int func_030048(Settings *settings, Actor *actor);
extern int func_089D30(void *min, void *max, void *owner);
extern void func_091A88(Joint *joint, unsigned char a, unsigned char b);
extern int func_091D18(char *data, char *player);
extern int func_093E98(Animation *animation, Joint *joint);
extern void func_093F80(char *record, int value);
extern void func_09D490(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);
extern int func_183368(Actor *arena, Actor *actor, Settings *settings, float near, float far);
extern void func_188C70(Actor *controller, Actor *actor, void (*callback)(Actor *actor));
extern void func_19C7E8(Actor *actor, int mode);
extern void func_19D5D0(Actor *actor);
extern void func_19D740(Actor *actor);
extern void func_19D7B0(Actor *actor);
extern void func_19D7D8(Actor *actor);

static inline int ResolveData(void *slot)
{
    unsigned int offset = *(unsigned int *)slot;

    if (offset == 0)
        return 0;
    *(char **)slot = D_0024FC54 + offset;
    return 1;
}

static inline int ResolveActor(Actor **slot)
{
    unsigned int offset = (unsigned int)*slot;
    Actor *target;

    if (offset == 0)
        return 0;
    target = (Actor *)(D_0024FC54 + offset);
    if (target->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = target;
    return 1;
}

static inline void JoinController(Actor **slot, Actor *actor, void (*callback)(Actor *actor))
{
    if (ResolveActor(slot)) {
        if (((unsigned char *)(*slot)->state)[0x60] < 12)
            func_188C70(*slot, actor, callback);
    } else if (callback) {
        callback(actor);
    }
}

static inline float GetTuning(int column)
{
    return D_00263A80.values[D_00264470 - 1][func_0288B8()][column];
}

static inline void InitProxy(Proxy *proxy, Actor *owner)
{
    proxy->kind = 2;
    proxy->owner = owner;
    proxy->prev = 0;
    proxy->next = 0;
}

static inline unsigned int ProxyFlags(Actor *o)
{
    Model *model = o->model;
    ModelEntry *entry = &model->entries[o->model_index];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (entry->option0C == 0)
        fl = alt;
    if (entry->option10 != 0)
        fl |= 0x100;
    if (entry->option14 != 0)
        fl |= 0x200;
    if (model->mode == 1)
        fl |= 0x800;
    if (((unsigned int)o->flags >> 3) & 1)
        fl |= 0x400;
    return fl;
}

static inline int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    proxy->far = far;
    func_09D490(&D_0027E978[far], proxy, min, max, flags);
}

static inline void RegisterProxy(Proxy *proxy, Actor *o, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_089D30(&min, &max, o) != 0)
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
}

int func_19B438(Actor *actor)
{
    State *state = actor->state;
    Settings *settings = actor->settings;
    int result;

    actor->options = (actor->options & 0xFFF0FFFF) | 0x20000;
    memset(state, 0, sizeof(*state));
    actor->flags |= 0x1000;
    if (!ResolveData(&settings->path))
        return 0;
    ResolveData(&settings->link48);
    func_030048(settings, actor);
    if (settings->controller != 0) {
        JoinController(&settings->controller, actor, func_19D7D8);
        actor->flags |= 0x30;
    }
    if (ResolveActor(&settings->arena)) {
        if (settings->controller == 0 && actor->mode != 4)
            state->slot = func_183368(settings->arena, actor, settings, 0.75f, 1.0f);
        else
            state->slot = 0xFF;
        ResolveData(&settings->link4C);
        ResolveData(&settings->event);
        func_093F80(state->record, 6);
        func_091D18(*actor->model->entries[actor->model_index].mesh + 0xC0, actor->animation->player);
        actor->animation->rotate = func_19D5D0;
        actor->animation->finished = func_19D740;
        func_091A88(&state->joint, 6, 1);
        func_093E98(actor->animation, &state->joint);
        actor->model->entries[actor->model_index].scale = 1.0f;
        actor->light = 0x40;
        actor->shade = 0x40;
        func_19D7B0(actor);
        func_19C7E8(actor, actor->mode);
        state->alarm = 0;
        state->range = GetTuning(2);
        InitProxy(&state->proxy, actor);
        RegisterProxy(&state->proxy, actor, ProxyFlags(actor) | 0x1010);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
