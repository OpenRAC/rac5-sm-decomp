/* RAC5 role
 * Symbol: func_156668
 * Name: ActivateCreature
 * Kind: descriptive
 * Subsystem: Moby / Multiplayer creature
 * Confidence: medium
 * Behavior: Activation of a creature in a multiplayer arena. It reads the
 *   health from the tuning table of the current level, installs the update
 *   function, adds the bounds of the object to the collision grid with flags
 *   from its model, and enters state 3.
 * Evidence: D_001CFED0 is indexed with the level number D_001D16A0 minus 16,
 *   func_155E68 is stored as the update function, func_086308 adds a box to a
 *   cell of the grid D_001DE578 and func_154A90 changes the state. The class
 *   name is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x156668; one complete USA placement
 */

/* LEVEL_19.REL:0x156668 */
typedef struct Object Object;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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

typedef struct {
    char pad_00[0xDC];
    void (*update_DC)(Object *object);
} Body;

typedef struct {
    unsigned short index_00;
    unsigned char kind_02;
    unsigned char grid_03;
    Object *owner_04;
    Vec3 low_08;
    Vec3 high_14;
    unsigned char region_20;
    char pad_21;
    unsigned short flags_22;
    char pad_24[0x1C];
    int word_40;
    float health_44;
    char pad_48[4];
    int word_4C;
} State;

struct Object {
    char pad_00[0x30];
    Vec3 position_30;
    char pad_3C[4];
    Class *class_40;
    unsigned char variant_44;
    char pad_45[3];
    Body *body_48;
    char pad_4C[0xC];
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern Grid D_001DE578[];
extern float D_001CFED0[][8];
extern int D_001D16A0;
extern void func_155E68(Object *object);
extern void func_086308(Grid *grid, State *entry, Vec3 *low, Vec3 *high, unsigned int flags);
extern void func_154A90(Object *object, int from, unsigned int to);

static inline float GetTuning(int column)
{
    return D_001CFED0[D_001D16A0 - 16][column];
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return (object->flags_64 >> bit) & 1;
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

static inline void InsertInGrid(State *entry, int grid, Vec3 *low, Vec3 *high, unsigned int flags)
{
    entry->grid_03 = grid;
    func_086308(&D_001DE578[grid], entry, low, high, flags);
}

void func_156668(Object *object)
{
    State *state = object->state_58;
    Object *owner;
    Vec3 low;
    Vec3 high;

    state->health_44 = GetTuning(1);
    state->word_4C = 0;
    object->body_48->update_DC = func_155E68;
    owner = state->owner_04;
    Add(&low, &state->low_08, &owner->position_30);
    Add(&high, &state->high_14, &owner->position_30);
    InsertInGrid(state, state->region_20, &low, &high, GetGridFlags(owner) | state->flags_22);
    state->word_40 = 0;
    func_154A90(object, 0xFF, 3);
}
