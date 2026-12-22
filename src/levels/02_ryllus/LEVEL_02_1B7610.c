/* RAC5 role
 * Symbol: func_1B7610
 * Name: UpdateStrikeAction
 * Kind: inferred
 * Subsystem: Actors / Combat actions
 * Confidence: medium
 * Behavior: While the phase from func_083378 lies between 0.5667 and 0.7 and
 *   the actor tracks an entity whose flag 0x20 is clear, it runs the melee
 *   probe func_014DA0. When the probe succeeds it calls func_01AE10 for an
 *   entity of kind 3, or the notify callback of the entity type otherwise, and
 *   gives up the tracking entry when the entity has flag 8. When func_0833A0
 *   reports that the current action has ended, it picks the next action with
 *   func_1B6650 (code 13 becomes 14) and starts it with func_1B5FC0.
 * Evidence: func_1D9698 reads the same 16-byte entry table and treats index
 *   0xFF and flag 0x20 as no entity. func_014DA0 tests distance and facing.
 *   The meaning of the action codes and of flag 8 is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B7610; one complete USA placement
 */

/* LEVEL_02.REL:0x1B7610 */
struct Entity;

typedef struct {
    char pad00[0x20];
    void (*notify)(struct Entity *self, int kind, int amount, float *pos, int extra, void *source, float power);
    char pad24[0x3F - 0x24];
    unsigned char kind;
} Type;

typedef struct Entity {
    char pad00[0x40];
    Type *type;
    char pad44[0x64 - 0x44];
    unsigned int flags;
} Entity;

typedef struct {
    Entity *entity;
    char pad04[12];
} Entry;

typedef struct {
    char pad00[0x54];
    Entry *entries;
} Table;

typedef struct {
    char pad00[0x60];
    Table *table;
    void *slots;
    char pad68[1];
    unsigned char entry;
    unsigned char slot;
} State;

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x45 - 0x3C];
    unsigned char action;
    char pad46[0x54 - 0x46];
    State *state;
} Actor;

extern float func_083378(void *o);
extern void func_1D9698(void *o, unsigned int sel);
extern int func_014DA0(Actor *o, float a, float b, float c);
extern int func_01AE10(int a, int b, float *pos, int c, int d, float unused, float dy);
extern void func_167A78(void *o, unsigned char idx);
extern int func_0833A0(Actor *o, int a);
extern int func_1B6650(Actor *o);
extern void func_1B5FC0(Actor *o, int state, int code);

static __inline__ Entity *GetEntity(Table *table, unsigned char index)
{
    Entry *entry = table->entries;

    entry += index;
    return entry->entity;
}

static __inline__ int IsActive(Entity *entity)
{
    unsigned int disabled = entity->flags & 0x20;

    return disabled == 0;
}

static __inline__ long long IsEntryActive(Table *table, unsigned char index)
{
    long long active;
    Entity *entity;

    active = 0;
    if (index != 0xFF) {
        entity = GetEntity(table, index);
        if (entity)
            active = IsActive(entity);
    }
    return active;
}

void func_1B7610(Actor *o)
{
    float phase = func_083378(o);
    State *st = o->state;
    Entity *entity;
    float power;
    int next;

    if (0.5666666626930237f <= phase && phase < 0.699999988079071f) {
        if (IsEntryActive(st->table, st->entry) & 0xFF) {
            power = 1.0f;
            func_1D9698(st->table, st->entry);
            if (func_014DA0(o, power, 2.0f, 0.699999988079071f)) {
                entity = GetEntity(st->table, st->entry);
                if (entity->type->kind == 3) {
                    func_01AE10(2, 1, o->pos, 0, (int)o, power, 0.0f);
                } else {
                    if (entity->type->notify)
                        entity->type->notify(entity, 2, 1, o->pos, 0, o, power);
                    if (entity->flags & 8) {
                        func_167A78(st->slots, st->slot);
                        st->entry = 0xFF;
                    }
                }
            }
        }
    }
    if (func_0833A0(o, 0)) {
        next = func_1B6650(o);
        if (next == 0xD)
            func_1B5FC0(o, o->action, 0xE);
        else
            func_1B5FC0(o, o->action, next & 0xFF);
    }
}
