/* USA LEVEL_01.REL:0x18DDF8, retained C attempt.
 * Initializes LunaNPC, relocates its links and installs its region and sound state.
 * pinned / gnu-ee-trial, -O2 -G0.
 * Linked 896 of 928 bytes, 222 differing words, first at +0x8.
 * Reopen with the original class search and per-link loop lifetimes and aligned memset site.
 */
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
    unsigned int flags;
    char pad_68[0x10];
    unsigned int region_flags;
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

extern ClassTable *D_00206D90;
extern unsigned int D_00206D94;
extern RegionPool D_0022F6F8[];
extern void *memset(void *, int, unsigned int);
extern int func_027408(int, int);
extern Actor *func_07C558(Class *, unsigned int, Actor *, int);
extern int func_031CF0(ActorConfig *, Actor *, ActorState *, int);
extern void func_18EBB0(Actor *, unsigned char, unsigned char);
extern void func_190290(Actor *);
extern int func_081D90(void *, void *, void *);
extern void func_095570(RegionPool *, Region *, Vec4 *, Vec4 *, unsigned int);
extern void func_089958(void *, unsigned char, unsigned char);
extern int func_08BDA0(ActorCallbacks *, int);

static inline int resolve_word(unsigned int *word)
{
    if (*word == 0)
        return 0;
    *word += D_00206D94;
    return 1;
}

static inline int resolve_actor(unsigned int *word)
{
    unsigned int offset = *word;
    Actor *actor;

    if (offset == 0)
        return 0;
    actor = (Actor *)(D_00206D94 + offset);
    if (actor->model == 0) {
        *word = 0;
        return 0;
    }
    *word = (unsigned int)actor;
    return 1;
}

static inline Class *find_class(unsigned int id)
{
    Class *class_entry = D_00206D90->classes;
    unsigned int i;

    for (i = 0; i < D_00206D90->count; ++i, ++class_entry) {
        if (class_entry->id == id)
            return class_entry;
    }
    return 0;
}

int func_18DDF8(Actor *actor)
{
    ActorConfig *config;
    ActorState *state;
    Class *class_entry;
    ModelPart *part;
    Vec4 lo, hi;
    unsigned int flags;
    unsigned int i;
    int wide;

    if (func_027408(1, 0xFF) != 0)
        return 0;

    state = actor->state;
    config = actor->config;
    actor->flags |= 0x1000;
    memset(state, 0, sizeof(*state));
    state->initialized = 1;
    for (i = 0; i < 11; ++i) {
        if (!resolve_word(&config->required[i]))
            return 0;
        resolve_actor(&config->neighbors[i]);
    }
    resolve_word(&config->optional_90);

    actor->callbacks->update = func_190290;
    class_entry = find_class(0xFB84AD53u);
    state->attachment = class_entry ? func_07C558(class_entry, 0xFB84AD53u, actor, 0xFF) : 0;
    if (state->attachment == 0 || !resolve_actor(&config->required_94) ||
        !func_031CF0(config, actor, state, 0x2E))
        return 0;

    func_18EBB0(actor, 0xFF, actor->mode);
    actor->flags |= 0x4005400;
    actor->region_flags = (actor->region_flags & 0xFFF0FFFFu) | 0x20000u;
    state->region.mode = 2;
    state->region.owner = actor;
    state->region.previous = 0;
    state->region.next = 0;

    for (i = 0; i < 12; ++i)
        resolve_actor(&config->linked_98[i]);

    part = &actor->model->parts[actor->part];
    flags = (actor->flags & 0x1420) | 1;
    if (part->options[0] != 0)
        flags |= 0x80;
    if (part->options[1] != 0)
        flags |= 0x100;
    if (part->options[2] != 0)
        flags |= 0x200;
    if (actor->model->variation == 1)
        flags |= 0x800;
    if (actor->flags & 8)
        flags |= 0x400;
    if (func_081D90(&lo, &hi, state->region.owner) != 0) {
        wide = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        state->region.wide = wide;
        func_095570(&D_0022F6F8[wide], &state->region, &lo, &hi, flags | 0x10);
    }

    func_089958(state->sound, 10, 1);
    func_08BDA0(actor->callbacks, (int)state->sound);
    return 1;
}
