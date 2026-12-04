/* Inside Clank NanoBot damage and state transitions.
 * USA LEVEL_09.REL at 18B280, measured 2 December 2026 using gnu-ee-trial.
 * The linked body is 520 bytes with 23 differing words starting at +0x134.
 * Revisit the call argument lifetimes, slot release and status-3 return path.
 */
typedef struct Obj Obj;
typedef struct ContactTable ContactTable;
typedef struct HitContext HitContext;

typedef struct {
    char pad00[0x2C];
    ContactTable *table;
    float contact[4];
    char pad40[0x24];
    unsigned char cell;
    char pad65[3];
    float health;
    float accumulated;
} State;

typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char pool;
} Slot;

typedef struct {
    char storage[0x68];
} Pool;

struct Obj {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    State *state;
    Slot *slot;
    char pad5C[8];
    unsigned int flags;
};

extern float D_0020D840[];
extern Pool D_00216E78[];

extern void func_079108(Obj *obj, int notify);
extern void func_0165D8(Obj *obj, int enabled, ContactTable *table, unsigned char index);
extern void func_1B4158(float contact[4], Obj *obj, const float *point,
                        const float *direction, HitContext *context,
                        float magnitude, float scale);
extern void func_091FB0(Pool *pool, unsigned int handle);
extern void func_18B490(Obj *obj, int mode);

static __inline__ void ReleaseSlot(Pool *pool, unsigned short *handle)
{
    unsigned short index = *handle;

    if (index != 0xFFFF) {
        func_091FB0(pool, index);
        *handle = 0xFFFF;
    }
}

int func_18B280(Obj *obj, int event, int damage_type, const float *point,
                const float *direction, HitContext *context, float damage)
{
    State *state;
    Slot *slot;

    if (obj->mode == 11 && event != 7)
        return 1;

    state = obj->state;
    if (event == 10) {
remove_object:
        func_079108(obj, 1);
        return 3;
    }

    if (event == 6 && state->health > 0.0f) {
        func_0165D8(obj, 1, state->table, state->cell);
    } else if (event == 7) {
        func_0165D8(obj, 0, state->table, state->cell);
    }

    state->health -= damage;
    if (state->health <= 0.0f) {
        if (event == 11)
            goto remove_object;
        func_0165D8(obj, 0, state->table, state->cell);
        func_1B4158(state->contact, obj, point, direction, context,
                    D_0020D840[damage_type], 0.0f);
        slot = obj->slot;
        ReleaseSlot(&D_00216E78[slot->pool], &slot->handle);
        func_18B490(obj, 11);
        obj->flags |= 8;
        return 3;
    }

    if (obj->mode != 12 && state->accumulated >= 1.5f) {
        func_18B490(obj, 12);
        state->accumulated = 0.0f;
    }
    return 2;
}
