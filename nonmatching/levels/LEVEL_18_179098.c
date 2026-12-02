/* USA LEVEL_18.REL:0x179098.
 * 740 body bytes, followed by four zero alignment bytes. The pinned route
 * leaves 92 differing words, first at +0x58 in the setup guard. Reopen on
 * link/slot lifetimes and the two code pointers stored by the slot helper.
 */
typedef struct Soldier Soldier;
typedef struct SoldierState SoldierState;
typedef struct Owner Owner;
typedef struct Link Link;
typedef struct Pool Pool;

typedef struct {
    char pad00[0xC];
    void *flag80, *flag100, *flag200;
    char pad18[0x10];
    float rate;
    char pad2C[8];
} ClassEntry;

typedef struct {
    char pad00[4];
    ClassEntry *entries;
    char pad08[0x37];
    unsigned char collision_mode;
} Class;

typedef struct {
    char pad00[0xDC];
    void (*update)(Soldier *);
} Controller;

struct Soldier {
    char pad00[0x30];
    float position[3];
    char pad3C[4];
    Class *cls;
    unsigned char class_index, subtype;
    char pad46[2];
    Controller *controller;
    char pad4C[8];
    Link *link;
    SoldierState *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xF];
    unsigned char timer;
    unsigned int behavior;
};

struct Link {
    char pad00[0x29];
    unsigned char mode;
    char pad2A[2];
    Owner *owner;
    void *required;
    unsigned char pad34, special, skip_collision;
};

struct Pool {
    char bytes[0x68];
};

struct SoldierState {
    unsigned short handle;
    unsigned char flags, pool;
    Soldier *source;
    float first[3], second[3];
    unsigned char proposed_pool;
    char pad21;
    unsigned short collision_flags;
    char pad24[8];
    float level_value;
    char pad30[0x28];
    int effects[4];
    char pad68[0x30];
    float initial_rate;
    float height_range[3];
    int value;
    unsigned char owner_slot, padAD, padAE, fade, padB0, pending;
    char padB2[2];
};

typedef struct {
    float pad00, value;
    char pad08[0x18];
} LevelSettings;

extern Pool D_001DE778[];
extern LevelSettings D_001D0250[];
extern int D_001D1A20;
extern void *memset(void *out, int value, unsigned int size);
extern int func_02CD90(unsigned char *link, void *owner);
extern void func_012E40(SoldierState *segment, Soldier *source, int mode, int flags);
extern void func_0857A0(Pool *pool, SoldierState *segment, float *a, float *b, unsigned int flags);
extern int func_179088(Soldier *object);
extern void func_17A9D0(Soldier *object);
extern void func_17AC40(Soldier *object);
extern int func_1496F0(Owner *owner, Soldier *soldier, Link *link, int (*value)(Soldier *),
                       void (*update)(Soldier *), float scale, float weight);
extern void func_1895B0(void *object, void *height_range);

static __inline__ void add_point(float *out, float *point, float *offset)
{
    out[0] = offset[0] + point[0];
    out[1] = offset[1] + point[1];
    out[2] = offset[2] + point[2];
}

int func_179098(Soldier *soldier)
{
    float first[4], second[4];
    SoldierState *state = soldier->state;
    Link *link = soldier->link;
    unsigned int i;

    soldier->behavior = (soldier->behavior & 0xFFF0FFFFu) | 0x20000u;
    memset(state, 0, sizeof(*state));
    if (soldier->subtype < 2) {
        if (!func_02CD90((unsigned char *)link, soldier) || link->required == 0)
            return 0;
    }
    func_012E40(state, soldier, 1, 0x1010);
    if (!link->skip_collision && soldier->subtype != 0x11) {
        Soldier *source = state->source;
        Class *cls = source->cls;
        ClassEntry *entry;
        unsigned int flags;

        add_point(first, source->position, state->first);
        add_point(second, source->position, state->second);
        entry = &cls->entries[source->class_index];
        flags = (source->flags & 0x1420) | 1;
        if (entry->flag80)
            flags |= 0x80;
        if (entry->flag100)
            flags |= 0x100;
        if (entry->flag200)
            flags |= 0x200;
        if (cls->collision_mode == 1)
            flags |= 0x800;
        if (source->flags & 8)
            flags |= 0x400;
        state->pool = state->proposed_pool;
        func_0857A0(&D_001DE778[state->pool], state, first, second, flags | state->collision_flags);
    }

    soldier->timer = 30;
    soldier->cls->entries[soldier->class_index].rate = 0.6f;
    soldier->controller->update = func_17A9D0;
    state->initial_rate = 3.0f;
    state->fade = 0;
    state->pending = 0;
    state->owner_slot = 0xFF;
    state->level_value = D_001D0250[D_001D1A20 - 16].value;
    for (i = 0; i < 4; ++i)
        state->effects[i] = 0;
    soldier->controller->update = func_17A9D0;
    if (link->special)
        link->mode = 3;
    state->owner_slot = func_1496F0(link->owner, soldier, link, func_179088, func_17AC40, 0.5f, 0.75f);
    func_1895B0(soldier, state->height_range);
    return 1;
}
