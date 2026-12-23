/* RAC5 role
 * Symbol: func_174768
 * Name: SetSentryTurretState
 * Kind: descriptive
 * Subsystem: Objects / SentryTurretMP
 * Confidence: high
 * Behavior: Changes the state of a multiplayer sentry turret unless it is
 *   already in that state; every change stops the sound and resets the
 *   animation speed. States 0 and 1 take the turret out of the collision grid,
 *   state 0 with the animation running backwards and state 1 with its
 *   particles freed. States 2 and 3 add it to the grid; state 2 also registers
 *   a targeting slot and state 3 starts animation 1.
 * Evidence: The turret update at LEVEL_16:0x171300 passes 2 when a target
 *   exists, 3 when the opening animation has ended and 0 without a target.
 *   func_0857A0 and func_085D88 add and remove an entry of the grid
 *   D_001DE778, func_1496F0 returns the slot of the actor, func_087CF8
 *   destroys a particle and func_072D30 stops a positional sound.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x174768; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x174768 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[0x34 - 0x18];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Object Object;

typedef struct {
    unsigned short index_00;
    unsigned char kind_02;
    unsigned char grid_03;
    Object *owner_04;
} GridEntry;

typedef struct {
    char pad_00[8];
    GridEntry entry_08;
    char pad_10[4];
    void *first_14[2];
    void *second_1C[2];
    void *sound_24;
    float time_28;
    char pad_2C[8];
    unsigned char fired_34;
    unsigned char byte_35;
    unsigned char slot_36;
    unsigned char byte_37;
} State;

typedef struct {
    char pad_00[8];
    float speed_08;
} Animation;

typedef struct {
    char pad_00[4];
    void *owner_04;
} Settings;

struct Object {
    char pad_00[0x40];
    Class *class_40;
    unsigned char variant_44;
    unsigned char state_45;
    unsigned char shot_46;
    char pad_47;
    Animation *animation_48;
    char pad_4C[8];
    Settings *settings_54;
    State *state_58;
    char pad_5C[8];
    int flags_64;
    char pad_68[8];
    float timer_70;
};

typedef struct {
    char bytes[0x68];
} Grid;

struct ActiveParticle {
    void *record;
};

extern Grid D_001DE778[];
extern struct ActiveParticle D_001A5848;

extern void func_072D30(void *sound);
extern void func_085D88(Grid *grid, unsigned int index);
extern void func_06F298(Object *object, float time, unsigned int index);
extern void func_06F370(Object *object, unsigned int animation, float blend, int a, int b, float start);
extern int func_1496F0(void *owner, void *actor, void *config, void *target, void *transition, float first, float second);
extern int func_073F50(Vec4 *low, Vec4 *high, void *object);
extern void func_0857A0(Grid *grid, GridEntry *entry, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_087CF8(void *particle);

static inline void StopSound(State *state)
{
    if (state->sound_24 != 0) {
        func_072D30(state->sound_24);
        state->sound_24 = 0;
    }
}

static inline void RemoveFromGrid(Grid *grid, unsigned short *index)
{
    if (*index != 0xFFFF) {
        func_085D88(grid, *index);
        *index = 0xFFFF;
    }
}

static inline void Remove(GridEntry *entry)
{
    RemoveFromGrid(&D_001DE778[entry->grid_03], &entry->index_00);
}

static inline void DestroyParticle(void *particle)
{
    if (particle == D_001A5848.record)
        D_001A5848.record = 0;
    else
        func_087CF8(particle);
}

static inline void Release(void **slots, unsigned int index)
{
    DestroyParticle(slots[index]);
    slots[index] = 0;
}

static inline void Reset(void **slot)
{
    *slot = 0;
}

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return ((unsigned int)object->flags_64 >> bit) & 1;
}

static inline unsigned int GetGridFlags(const Object *object)
{
    const Variant *variant = &object->class_40->variants_04[object->variant_44];
    unsigned int flags = (object->flags_64 & 0x1420) | 1 | (variant->word_0C ? 0x80 : 0);

    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (object->class_40->kind_3F == 1)
        flags |= 0x800;
    if (GetFlag(object, 3))
        flags |= 0x400;
    return flags;
}

static inline int IsLarge(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Insert(GridEntry *entry, int grid, Vec4 *low, Vec4 *high, unsigned int flags)
{
    entry->grid_03 = grid;
    func_0857A0(&D_001DE778[grid], entry, low, high, flags);
}

static inline void InsertInGrid(GridEntry *entry, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_073F50(&low, &high, entry->owner_04))
        Insert(entry, IsLarge(high.x - low.x, high.z - low.z), &low, &high, flags);
}

static inline unsigned char IsInGrid(const GridEntry *entry)
{
    return entry->index_00 != 0xFFFF;
}

static inline void AddToGrid(Object *object, GridEntry *entry)
{
    if (!IsInGrid(entry))
        InsertInGrid(entry, GetGridFlags(object) | 0x10);
}

void func_174768(Object *object, unsigned char next)
{
    State *state = object->state_58;
    Settings *settings = object->settings_54;
    unsigned int i;

    if (object->state_45 == next)
        return;
    StopSound(state);
    object->animation_48->speed_08 = 1.0f;
    object->flags_64 &= ~0x20;
    object->flags_64 &= ~0x800;
    switch (next) {
    case 0:
        Remove(&state->entry_08);
        object->flags_64 |= 0x400;
        func_06F298(object, 1.0f, 0);
        object->animation_48->speed_08 = -1.0f;
        state->byte_35 = 0;
        object->flags_64 &= ~0x800;
        state->time_28 = 50.0f;
        state->byte_37 = 0;
        break;
    case 2:
        state->slot_36 = func_1496F0(settings->owner_04, object, 0, 0, 0, 1.0f, 1.5f);
        func_06F298(object, 0.0f, 0);
        object->flags_64 &= ~0x800;
        object->flags_64 &= ~0x400;
        AddToGrid(object, &object->state_58->entry_08);
        break;
    case 3:
        func_06F370(object, 1, 0.125f, 0, 1, 0.0f);
        object->animation_48->speed_08 = 0.5f;
        object->shot_46 = 0;
        object->flags_64 &= ~0x800;
        state->fired_34 = 0;
        AddToGrid(object, &state->entry_08);
        break;
    case 1:
        object->timer_70 = 0.0f;
        StopSound(state);
        for (i = 0; i < 2; i++) {
            if (state->first_14[i] != 0) {
                Release(state->first_14, i);
                Reset(&state->first_14[i]);
            }
            if (state->second_1C[i] != 0) {
                Release(state->second_1C, i);
                Reset(&state->second_1C[i]);
            }
        }
        Remove(&state->entry_08);
        break;
    }
    object->state_45 = next;
}
