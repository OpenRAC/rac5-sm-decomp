/* RAC5 role
 * Symbol: func_18DDF8
 * Name: LunaNpcActivate
 * Kind: descriptive
 * Subsystem: Actors / Luna character
 * Confidence: high
 * Behavior: Activates the Luna character and returns 1, or returns 0 when
 *   flag 255 of group 1 is set or a required part is missing. It clears the
 *   0x500-byte state, turns the stored offsets of the configuration into
 *   addresses and drops links to actors without a model, creates the attached
 *   object of class 0xFB84AD53, sets the actor flags and kind, and stores its
 *   collision node in the small or large spatial tree. At the end it prepares
 *   the sound record and starts it.
 * Evidence: The class callback names this body LunaNPC::activate.
 *   func_07C558 creates an object from a class entry, func_081D90 returns the
 *   bounds and func_095570 inserts the node with them. What func_18EBB0 and
 *   func_031CF0 configure is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x18DDF8; one complete USA placement
 */

/* LEVEL_01.REL:0x18DDF8 */
typedef struct Actor Actor;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    unsigned int options[3];
    char pad_18[0x1C];
} ModelPart;

typedef struct {
    char pad_00[4];
    ModelPart *parts;
    char pad_08[0x37];
    unsigned char variation;
} Model;

typedef struct {
    unsigned int next;
    char pad_04[0xA];
    unsigned char mode, wide;
    Actor *owner;
    unsigned int previous;
} Region;

typedef struct {
    char pad_00[0x38];
    unsigned int required[11];
    unsigned int neighbors[11];
    unsigned int optional_90;
    unsigned int required_94;
    unsigned int linked_98[12];
} ActorConfig;

typedef struct {
    char pad_00[0x450];
    Region region;
    char pad_468[0x3C];
    Actor *attachment;
    char pad_4A8[4];
    unsigned char sound[0x4D];
    unsigned char initialized;
    char pad_4FA[6];
} ActorState;

typedef struct {
    char pad_00[0xDC];
    void (*update)(Actor *);
} ActorCallbacks;

struct Actor {
    char pad_00[0x40];
    Model *model;
    unsigned char part, mode;
    char pad_46[2];
    ActorCallbacks *callbacks;
    char pad_4C[8];
    ActorConfig *config;
    ActorState *state;
    char pad_5C[8];
    union {
        unsigned int word;
        struct {
            unsigned int low : 3;
            unsigned int solid : 1;
        } bits;
    } flags;
    char pad_68[0x10];
    unsigned int pad_78 : 16;
    unsigned int kind : 4;
};

typedef struct {
    char pad_00[0x24];
    unsigned int id;
    char pad_28[0x1C];
} Class;

typedef struct {
    char pad_00[0x34];
    Class *classes;
    unsigned int count;
} ClassTable;

typedef struct {
    char pad_00[0x68];
} RegionPool;

extern struct {
    ClassTable *classes;
} D_00206D90;
extern unsigned int D_00206D94;
extern RegionPool D_0022F6F8[];
extern void *memset(void *, int, unsigned int);
extern unsigned int func_027408(int, unsigned int);
extern Actor *func_07C558(Class *, unsigned int, Actor *, int);
extern int func_031CF0(ActorConfig *, Actor *, ActorState *, int);
extern void func_18EBB0(Actor *, unsigned char, unsigned char);
extern void func_190290(Actor *);
extern int func_081D90(void *, void *, void *);
extern void func_095570(RegionPool *, Region *, Vec4 *, Vec4 *, unsigned int);
extern void func_089958(void *, unsigned char, unsigned char);
extern int func_08BDA0(ActorCallbacks *, int);

static inline int ResolveWord(unsigned int *word)
{
    if (*word == 0)
        return 0;
    *word = D_00206D94 + *word;
    return 1;
}

static inline int ResolveActor(unsigned int *word)
{
    Actor *actor;

    if (*word == 0)
        return 0;
    actor = (Actor *)(D_00206D94 + *word);
    if (actor->model == 0) {
        *word = 0;
        return 0;
    }
    *word = (unsigned int)actor;
    return 1;
}

static inline Class *FindClass(ClassTable *table, unsigned int id)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->classes[i].id == id)
            return &table->classes[i];
    }
    return 0;
}

static inline Actor *CreateActor(unsigned int id, Actor *parent)
{
    Class *entry = FindClass(D_00206D90.classes, id);
    Actor *actor;

    if (entry == 0)
        actor = 0;
    else
        actor = func_07C558(entry, id, parent, 0xFF);
    return actor;
}

static inline int ResolveReference(unsigned int *word)
{
    return ResolveWord(word);
}

static inline int ResolveLink(unsigned int *word)
{
    return ResolveActor(word);
}

static inline void InitRegion(Region *region, Actor *owner)
{
    region->mode = 2;
    region->owner = owner;
    region->previous = 0;
    region->next = 0;
}

static inline void AddRegion(RegionPool *pool, Region *region, Vec4 *lo, Vec4 *hi, unsigned int flags)
{
    func_095570(pool, region, lo, hi, flags);
}

static inline unsigned int GetFlags(Actor *actor)
{
    ModelPart *part = &actor->model->parts[actor->part];
    unsigned int flags;

    flags = (actor->flags.word & 0x1420) | 1 | (part->options[0] != 0 ? 0x80 : 0);
    if (part->options[1] != 0)
        flags |= 0x100;
    if (part->options[2] != 0)
        flags |= 0x200;
    if (actor->model->variation == 1)
        flags |= 0x800;
    if (actor->flags.bits.solid)
        flags |= 0x400;
    return flags;
}

static inline int Register(Actor *actor, Region *region, unsigned int extra)
{
    Vec4 lo;
    Vec4 hi;
    unsigned int flags = GetFlags(actor) | extra;
    float width;
    float depth;
    int wide;

    if (func_081D90(&lo, &hi, region->owner) == 0)
        return 0;
    width = hi.x - lo.x;
    depth = hi.z - lo.z;
    if (width > 8.0f || depth > 8.0f)
        wide = 1;
    else
        wide = 0;
    region->wide = wide;
    AddRegion(&D_0022F6F8[wide], region, &lo, &hi, flags);
    return 1;
}

int func_18DDF8(Actor *actor)
{
    ActorConfig *config;
    ActorState *state;
    unsigned int i;
    unsigned int j;

    if (func_027408(1, 0xFF) != 0)
        return 0;
    state = actor->state;
    config = actor->config;
    actor->flags.word |= 0x1000;
    memset(state, 0, sizeof(*state));
    state->initialized = 1;
    for (i = 0; i < 11; i++) {
        if (!ResolveReference(&config->required[i]))
            return 0;
        ResolveLink(&config->neighbors[i]);
    }
    ResolveReference(&config->optional_90);
    actor->callbacks->update = func_190290;
    state->attachment = CreateActor(0xFB84AD53, actor);
    if (state->attachment == 0)
        return 0;
    if (!ResolveLink(&config->required_94))
        return 0;
    if (!func_031CF0(config, actor, state, 0x2E))
        return 0;
    func_18EBB0(actor, 0xFF, actor->mode);
    actor->flags.word |= 0x4005400;
    actor->kind = 2;
    InitRegion(&state->region, actor);
    for (j = 0; j < 12; j++)
        ResolveLink(&config->linked_98[j]);
    Register(actor, &state->region, 0x10);
    func_089958(state->sound, 10, 1);
    func_08BDA0(actor->callbacks, (int)state->sound);
    return 1;
}
