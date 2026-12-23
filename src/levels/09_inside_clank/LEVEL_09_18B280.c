/* RAC5 role
 * Symbol: func_18B280
 * Name: DamageNanoBot
 * Kind: descriptive
 * Subsystem: Enemies / Damage
 * Confidence: medium
 * Behavior: Damage callback of a nano bot. While dying it only accepts event
 *   7 (result 1). Event 10 removes it. Events 6 and 7 switch a flag of its
 *   group slot. The amount is taken from its health: with health left it may
 *   enter mode 12 and returns 2; at zero it computes a launch from a speed
 *   table, releases its collision proxy, enters mode 11 and returns 3, or is
 *   removed at once for event 11.
 * Evidence: func_0165D8 sets the slot flag, func_1B4158 fills a launch
 *   record from a point and a direction, func_091FB0 frees a proxy of the
 *   grids D_00216E78 and func_18B490 changes the mode. The names of the events
 *   and modes are not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x18B280; one complete USA placement
 */

/* LEVEL_09.REL:0x18B280 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x58];
    void *slots;
} Group;

typedef struct {
    unsigned short index;
    char pad02;
    unsigned char grid;
} Handle;

typedef struct {
    char pad00[0x68];
} Grid;

typedef struct {
    float direction[3];
    float decay;
} Impulse;

typedef struct {
    char pad00[0x2C];
    Group *group;
    Impulse impulse;
    char pad40[0x64 - 0x40];
    unsigned char slot;
    char pad65[3];
    float health;
    float stagger;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x54 - 0x46];
    State *state;
    Handle *proxy;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
} Object;

extern const float D_0020D840[];
extern Grid D_00216E78[];

extern void func_0165D8(Object *object, int enabled, Group *group, unsigned char slot);
extern void func_079108(Object *object, int notify);
extern void func_091FB0(Grid *grid, unsigned int index);
extern void func_18B490(Object *object, unsigned char mode);
extern void func_1B4158(float speed, float spread, Impulse *impulse, Object *object, const Vec3 *from, const Vec3 *direction,
                        Object *attacker);

static inline void Release(Grid *grid, Handle *handle)
{
    if (handle->index != 0xFFFF) {
        func_091FB0(grid, handle->index);
        handle->index = 0xFFFF;
    }
}

int func_18B280(Object *object, int event, int level, float damage, const Vec3 *from, const Vec3 *direction, Object *attacker)
{
    State *state;

    if (object->mode == 11 && event != 7)
        return 1;
    state = object->state;
    if (event == 10) {
        func_079108(object, 1);
        return 3;
    }
    if (event == 6 && state->health > 0.0f)
        func_0165D8(object, 1, state->group, state->slot);
    else if (event == 7)
        func_0165D8(object, 0, state->group, state->slot);
    state->health -= damage;
    if (state->health <= 0.0f) {
        if (event == 11) {
            func_079108(object, 1);
        } else {
            func_0165D8(object, 0, state->group, state->slot);
            func_1B4158(D_0020D840[level], 0.0f, &state->impulse, object, from, direction, attacker);
            Release(&D_00216E78[object->proxy->grid], object->proxy);
            func_18B490(object, 11);
            object->flags |= 8;
        }
        return 3;
    }
    if (object->mode != 12 && state->stagger >= 1.5f) {
        func_18B490(object, 12);
        state->stagger = 0.0f;
    }
    return 2;
}
