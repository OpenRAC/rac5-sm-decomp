/* RAC5 role
 * Symbol: func_1CC860
 * Name: DamageEnemy
 * Kind: descriptive
 * Subsystem: Enemies / Damage
 * Confidence: medium
 * Behavior: Damage handler of an enemy. Dying enemies ignore everything but
 *   event 7, event 10 removes the object at once, and events 6 and 7 switch
 *   its attachment on or off. An enemy with a controller ignores the hit
 *   (result 1). Otherwise the damage is taken from its health: while health
 *   remains it may enter mode 0x1A and returns 2; at zero it drops the
 *   attachment, removes itself or computes a launch from speed and spread
 *   tables, releases its collision proxy, enters mode 0x16 and returns 3.
 * Evidence: func_1E2BB0 computes a launch from two table values selected by
 *   the third argument, func_098950 frees a collision proxy and func_07FAE8
 *   removes an object. The names of the events, of the modes and of the
 *   controller are not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1CC860; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1CC860 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x18];
    unsigned char flags_18;
    char pad_19[3];
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slots_58;
} Attachment;

typedef struct {
    unsigned short index_00;
    unsigned char unk_02;
    unsigned char pool_03;
} Handle;

typedef struct {
    char pad_00[0x68];
} Pool;

typedef struct {
    char pad_00[0x2C];
    Attachment *attachment_2C;
    char pad_30[0xC];
    void *controller_3C;
} Setup;

typedef struct {
    Handle proxy_00;
    char pad_04[0x44 - 4];
    float effect_44[7];
    unsigned char slot_60;
    char pad_61[0xF];
    float health_70;
    float hold_74;
} State;

typedef struct {
    char pad_00[0x45];
    unsigned char mode_45;
    char pad_46[0xE];
    Setup *setup_54;
    State *state_58;
} Obj;

extern Pool D_00249EF8[];
extern float D_00242CC0[];
extern float D_00242CD0[];

extern void func_016E88(Obj *o, int enabled, Attachment *attachment, unsigned char slot);
extern void func_07FAE8(Obj *o, int notify);
extern void func_098950(Pool *pool, unsigned int index);
extern void func_187400(Obj *o);
extern void func_1CDCA0(Obj *o, int mode);
extern void func_1E2BB0(float speed, float spread, float *out, Obj *o, const Vec3 *from, const Vec3 *dir, Obj *other);

static __inline__ Slot *GetSlot(Attachment *a, int slot)
{
    return &a->slots_58[slot];
}

static __inline__ void Release(Pool *pool, Handle *h)
{
    if (h->index_00 != 0xFFFF) {
        func_098950(pool, h->index_00);
        h->index_00 = 0xFFFF;
    }
}

int func_1CC860(Obj *o, int event, int level, float damage, const Vec3 *from, const Vec3 *dir, Obj *attacker)
{
    Setup *setup = o->setup_54;
    State *st = o->state_58;

    if ((o->mode_45 == 0x16 || o->mode_45 == 0x17) && event != 7)
        return 1;
    if (event == 10) {
    remove:
        func_07FAE8(o, 1);
        return 3;
    }
    if (event == 6 && st->health_70 > 0.0f)
        func_016E88(o, 1, setup->attachment_2C, st->slot_60);
    else if (event == 7)
        func_016E88(o, 0, setup->attachment_2C, st->slot_60);
    if (setup->controller_3C != 0)
        return 1;
    st->health_70 -= damage;
    if (st->health_70 <= 0.0f) {
        func_016E88(o, 0, setup->attachment_2C, st->slot_60);
        if (event == 11)
            goto remove;
        func_016E88(o, 0, setup->attachment_2C, st->slot_60);
        if (setup->attachment_2C != 0)
            GetSlot(setup->attachment_2C, st->slot_60)->flags_18 &= ~4;
        if (o->mode_45 == 0xB || o->mode_45 == 0xC) {
            func_187400(o);
            goto remove;
        }
        func_1E2BB0(D_00242CC0[level], D_00242CD0[level], st->effect_44, o, from, dir, attacker);
        Release(&D_00249EF8[st->proxy_00.pool_03], &st->proxy_00);
        func_1CDCA0(o, 0x16);
        return 3;
    }
    if (st->hold_74 >= 1.5f && o->mode_45 != 0x1A && level != 0) {
        func_1CDCA0(o, 0x1A);
        st->hold_74 = 0.0f;
    }
    return 2;
}
