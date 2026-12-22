/* RAC5 role
 * Symbol: func_1C2C08
 * Name: DamageEnemy
 * Kind: descriptive
 * Subsystem: Enemies / Damage
 * Confidence: medium
 * Behavior: Damage callback of an enemy. It ignores the call in modes 0 and
 *   3. When the attacker is of type 0x9707D8E6, a byte of the state is set and
 *   one player flag is clear, it sends a hit of its own at the enemy's
 *   position, with one player word cleared for the call. Events 6 and 7 set
 *   and clear a flag on the enemy's slot, and event 10 removes the enemy.
 *   Modes 15 and early 16 are immune. Otherwise the amount is taken off the
 *   health; at zero the enemy is removed or gets a knock-back velocity and
 *   enters mode 15, and a counter is raised in level 7. Returns 1 when
 *   ignored, 2 when alive and 3 when dead.
 * Evidence: func_1DA1A8 builds a knock-back velocity from two tables indexed
 *   by the hit level. func_177AE0 removes a member of a group and func_07E7F0
 *   tears an object down. func_0285F0 gives a row of the damage table
 *   D_0022EB00 for the level number D_0022F4F0. Most mode numbers are only
 *   known from the comparisons here.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1C2C08; one complete USA placement
 */

/* LEVEL_07.REL:0x1C2C08 */
typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x18];
    unsigned char flags;
    char pad_19[3];
} Slot;

typedef struct {
    Slot slots[12];
    char pad_150[8];
    unsigned char active;
} SlotPool;

typedef struct {
    char pad_00[0x58];
    SlotPool *pool;
} Owner;

typedef struct {
    char pad_00[0x2C];
    Owner *owner;
    char pad_30[8];
    void *group;
} Config;

typedef struct {
    char pad_00[0x2C];
    float health;
    Vec4 velocity;
    char pad_40[0x18];
    int handles[4];
    char pad_68[0x30];
    float field_98;
    char pad_9C[0xC];
    unsigned char slot;
    char pad_A9[2];
    unsigned char field_AB;
    char pad_AC[2];
    unsigned char group_index;
} State;

typedef struct {
    char pad_00[0x24];
    unsigned int id;
} Type;

struct Object {
    char pad_00[0x20];
    Vec4 forward;
    Vec4 position;
    Type *type;
    char pad_44;
    unsigned char mode;
    unsigned char phase;
    char pad_47[0xD];
    Config *config;
    State *state;
    char pad_5C[8];
    int flags;
};

typedef struct {
    char pad_000[0x960];
    unsigned long flags;
    char pad_968[0x1C];
    int field_984;
} Player;

typedef struct {
    char pad_00[8];
    unsigned char count;
    char pad_09[3];
    unsigned char limit;
} Counter;

typedef struct {
    char pad_00[0x20];
    float damage[8][4][4];
} WeaponTable;

extern Player D_0024AA40;
extern WeaponTable D_0022EB00;
extern int D_0022F4F0;
extern Counter D_00246830;
extern float D_0023D658[];
extern float D_0023D668[];

extern void *memset(void *p, int c, unsigned int n);
extern void func_0177D0(Object *object, int enabled, Owner *owner, unsigned char index);
extern int func_01AB70(int event, int level, Vec4 *from, Vec4 *direction, Object *source, float amount, float height);
extern int func_0285F0(void);
extern void func_07E7F0(Object *object, int notify);
extern void func_177AE0(void *group, int index);
extern void func_1C2FF8(Object *object, int mode);
extern void func_1DA1A8(float speed, float spread, Vec4 *out, Object *object, Vec4 *from, Vec4 *direction, Object *source);
extern void func_1DC000(Object *object, int *handles);

static __inline__ float GetWeaponDamage(WeaponTable *table, int column)
{
    return table->damage[D_0022F4F0 - 1][func_0285F0()][column];
}

static __inline__ void FreeSlot(Owner *owner, int index)
{
    SlotPool *pool = owner->pool;
    Slot *slot = &pool->slots[index];

    if (slot->flags & 1)
        pool->active--;
    memset(slot, 0, sizeof(Slot));
}
static __inline__ void Remove(Object *object, Config *config, State *state)
{
    if (config->group) {
        if (state->slot != 0xFF) {
            FreeSlot(config->owner, state->slot);
            state->slot = 0xFF;
        }
        func_177AE0(config->group, state->group_index);
    } else {
        func_07E7F0(object, 1);
    }
}

int func_1C2C08(float amount, Object *object, int event, int level, Vec4 *from, Vec4 *direction, Object *source)
{
    State *state;
    Config *config;

    state = object->state;
    config = object->config;
    if (object->mode == 0 || object->mode == 3)
        return 1;
    if (source && source->type->id == 0x9707D8E6 && state->field_AB && !(D_0024AA40.flags & 0x80000000000UL)) {
        int saved = D_0024AA40.field_984;
        float damage;

        D_0024AA40.field_984 = 0;
        damage = GetWeaponDamage(&D_0022EB00, 0);
        func_01AB70(12, 1, &object->position, &object->forward, object, damage, 0.0f);
        D_0024AA40.field_984 = saved;
    }
    if (event == 6 && state->health > 0.0f) {
        func_0177D0(object, 1, config->owner, state->slot);
    } else if (event == 7) {
        func_0177D0(object, 0, config->owner, state->slot);
    } else if (event == 10) {
        Remove(object, config, state);
        return 3;
    }
    if (object->mode == 15)
        return 1;
    if (object->mode == 16 && object->phase < 3)
        return 1;
    state->health -= amount;
    func_1DC000(object, state->handles);
    if (state->health <= 0.0f) {
        func_0177D0(object, 0, config->owner, state->slot);
        if (event == 11) {
            Remove(object, config, state);
        } else {
            func_1DA1A8(D_0023D658[level], D_0023D668[level], &state->velocity, object, from, direction, source);
            object->flags |= 8;
            func_1C2FF8(object, 15);
        }
        if (D_0022F4F0 == 7) {
            if ((unsigned int)(D_00246830.limit - 1) < 0x3F)
                D_00246830.count++;
        }
        return 3;
    }
    if (level != 0 && state->field_98 >= 3.0f) {
        func_1C2FF8(object, 14);
        state->field_98 = 0.0f;
    }
    return 2;
}
