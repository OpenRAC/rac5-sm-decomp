/* RAC5 role
 * Symbol: func_164C70
 * Name: DropshipC::activate
 * Kind: recovered
 * Subsystem: Level objects / Dream sequence drop ship
 * Confidence: high
 * Behavior: Turns eight actor references and three plain offsets of the
 *   parameters into addresses and returns 0 when one is missing. It installs
 *   two handlers in the actor class, sets up two material records, registers
 *   the collision node in one of two pools chosen by its size, clears the
 *   motion vectors, takes the stored health and shows it on a display channel,
 *   and hides the marker and the ship. When the flag D_0021BA11 is set it
 *   shows the marker again and returns -1, else 1.
 * Evidence: The class method table names this body DropshipC::activate. The
 *   references resolve against the level base D_0021B094 with the same test as
 *   other activate bodies, the node goes to func_0973F8 with a flag word built
 *   from the model entry, and D_0021B9DC is the only value copied into the
 *   health field and is preset to 12000 when func_0285F0 returns true. The
 *   field names hull, glass, marker and label are assumptions.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x164C70; one complete USA placement
 */

/* LEVEL_07.REL:0x164C70 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Actor Actor;

typedef struct {
    unsigned char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    unsigned char pad_18[0x1C];
} ModelEntry;

typedef struct {
    int field_00;
    ModelEntry *entries;
    unsigned char pad_08[0x37];
    unsigned char mode;
} Model;

typedef struct {
    unsigned char pad_00[0xDC];
    void (*damage)(Actor *actor);
    void (*death)(Actor *actor);
} ActorClass;

typedef struct {
    int link;
    unsigned char pad_04[0xA];
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
    int backlink;
} Node;

typedef struct {
    unsigned int body;
    unsigned int door;
    unsigned int ramp;
    unsigned int engine;
    unsigned int points[3];
    unsigned int left_gun;
    unsigned int right_gun;
    unsigned int marker;
    unsigned int label;
} Parameters;

typedef struct {
    unsigned char data[0x44];
} Material;

typedef struct {
    Node node;
    Material hull;
    Material glass;
    Vec3 position;
    Vec3 target;
    int field_B8;
    int field_BC;
    int field_C0;
    int field_C4;
    int field_C8;
    Vec3 velocity;
    unsigned char pad_D8[8];
    int field_E0;
    unsigned char channel[0x28];
    float health;
    unsigned char field_110;
    unsigned char field_111;
    signed char field_112;
} State;

struct Actor {
    unsigned char pad_00[0x30];
    Vec3 position;
    float field_3C;
    Model *model;
    unsigned char model_index;
    unsigned char pad_45[3];
    ActorClass *actor_class;
    unsigned char pad_4C[8];
    Parameters *parameters;
    State *state;
    unsigned char pad_5C[8];
    int flags;
};

typedef struct {
    unsigned char pad_00[0x68];
} Pool;

extern unsigned int D_0021B094;
extern float D_0021B9DC;
extern unsigned int D_0021B9E0[1];
extern unsigned int D_0021B9E4[1];
extern unsigned char D_0021BA11;
extern int D_0022F4F0;
extern Vec3 D_0022CB78;
extern char D_00234B90[];
extern Pool D_00244FF8[2];

extern void func_165FA8(Actor *actor);
extern void func_166148(Actor *actor);
extern unsigned int func_027888(int index, unsigned int bit);
extern int func_0285F0(void);
extern void func_07A3C8(unsigned char *channel, int a, int b, int c, char *table);
extern int func_083F28(float *low, float *high, Actor *actor);
extern void func_08B9F0(Material *material, int kind, int variant);
extern int func_08DE00(ActorClass *actor_class, Material *material);
extern void func_0973F8(Pool *pool, Node *node, float *low, float *high, unsigned int flags);

static inline int Resolve(unsigned int *slot)
{
    unsigned int offset = *slot;
    Actor *linked;

    if (offset == 0)
        return 0;
    linked = (Actor *)(D_0021B094 + offset);
    if (linked->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)linked;
    return 1;
}

static inline int Relocate(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = D_0021B094 + *slot;
    return 1;
}

static inline void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline int IsLarge(float *low, float *high)
{
    float dx = high[0] - low[0];
    float dz = high[2] - low[2];

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline unsigned int NodeFlags(Actor *actor)
{
    ModelEntry *entry = &actor->model->entries[actor->model_index];
    unsigned int base = actor->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->option_0C == 0)
        flags = plain;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if (((unsigned int)actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void RegisterNode(Actor *actor, Node *node, unsigned int flags)
{
    float low[4];
    float high[4];

    if (func_083F28(low, high, node->owner)) {
        int large = IsLarge(low, high);

        node->pool = large;
        func_0973F8(&D_00244FF8[large], node, low, high, flags);
    }
}

static inline void SetupNode(Actor *actor, Node *node)
{
    node->kind = 2;
    node->owner = actor;
    node->backlink = 0;
    node->link = 0;
}

static inline void Hide(Actor *actor)
{
    actor->flags |= 0x20;
    actor->flags |= 0x10;
}

static inline void Show(Actor *actor)
{
    actor->flags &= ~0x20;
    actor->flags &= ~0x10;
}

static inline int LevelIndex(void)
{
    int level = D_0022F4F0;

    if (level == 0x16)
        level = 3;
    else if (level == 0x17)
        level = 6;
    return level;
}

int func_164C70(Actor *actor)
{
    Parameters *p = actor->parameters;
    State *state = actor->state;
    Actor *marker;
    unsigned int i;

    if (!Resolve(&p->body) || !Resolve(&p->door) || !Resolve(&p->ramp) || !Resolve(&p->engine)
        || !Resolve(&p->left_gun) || !Resolve(&p->right_gun) || !Resolve(&p->marker) || !Resolve(&p->label))
        return 0;
    for (i = 0; i < 3; i++) {
        if (!Relocate(&p->points[i]))
            return 0;
    }
    actor->actor_class->damage = func_165FA8;
    actor->actor_class->death = func_166148;
    actor->flags |= 0x400;
    func_08B9F0(&state->hull, 2, 1);
    func_08B9F0(&state->glass, 3, 1);
    func_08DE00(actor->actor_class, &state->hull);
    func_08DE00(actor->actor_class, &state->glass);
    SetupNode(actor, &state->node);
    RegisterNode(actor, &state->node, NodeFlags(actor) | 0x1010);
    Copy(&state->position, &D_0022CB78);
    Copy(&state->target, &D_0022CB78);
    Copy(&state->velocity, &D_0022CB78);
    state->field_C4 = 0;
    state->field_C8 = 0;
    state->field_110 = 0;
    state->field_BC = 0;
    state->field_C0 = 0;
    state->field_E0 = 0;
    if (func_0285F0())
        D_0021B9DC = 12000.0f;
    state->health = D_0021B9DC;
    func_07A3C8(state->channel, 4, 0x47, 0x48, D_00234B90);
    marker = (Actor *)p->marker;
    Hide(marker);
    D_0021B9E0[0] = 0xFFFF0000;
    D_0021B9E4[0] = 0xFFFF0000;
    actor->flags |= 0x40030;
    state->field_112 = -1;
    if (D_0021BA11) {
        if (!func_027888(LevelIndex() * 2 + 2, 2))
            ((Actor *)p->label)->position.y = 25.375f;
        Show(marker);
        return -1;
    }
    return 1;
}
