/* RAC5 role
 * Symbol: func_199130
 * Name: DamageShieldedBoss
 * Kind: descriptive
 * Subsystem: Enemies / Damage reaction
 * Confidence: medium
 * Behavior: Damage handler of a boss with a shield. While a panel object
 *   exists the hit is forwarded to it and one voice sound is started. In modes
 *   0x16 and 0x17 the hit is ignored and 1 is returned. Otherwise the damage
 *   is taken from the shield, or from the health in phases 1 and 5, with both
 *   values clamped at zero, and the mode is changed according to the phase and
 *   the remaining health. It returns 2 for a health hit, 3 when the health
 *   reaches zero in phase 5 and 1 for a shield hit.
 * Evidence: func_199540 receives the new mode in every branch, func_1B2328
 *   is the damage handler of the panel, and the health is divided by a value
 *   of the table D_0022DD30 chosen by func_027B98 before the comparison with
 *   0.66. The names of the phases and modes are unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x199130; one complete USA placement
 */

/* LEVEL_10.REL:0x199130 */
typedef struct Obj Obj;

typedef struct State {
    char pad_00[0x1C];
    int phase;
    char pad_20[4];
    float health;
    Obj *panel;
    char pad_2C[4];
    float shield;
    char pad_34[0x11C];
    int voice;
    float cooldown;
} State;

struct Obj {
    char pad_00[0x45];
    unsigned char mode;
    char pad_46[0x12];
    State *state;
};

typedef struct Sound {
    char pad_00[0x14];
    float x;
    float y;
    float z;
    float w;
} Sound;

extern Sound *D_003A02F0;
extern float D_0022DD30[];

extern int func_1B2328(Obj *o, int element, int kind, float *point, void *context, Obj *attacker);
extern void func_081000(Obj *o, Sound *sound, int *voice, int a, int b, int c, int d, int e, float x, float y, float z,
                        float w);
extern void func_199540(Obj *o, int mode);
extern int func_027B98(void);

static __inline__ void PlaySound(Obj *o, Sound *sound, int *voice)
{
    if (sound != 0)
        func_081000(o, sound, voice, 0, 0, 0, 0, 1, sound->x, sound->y, sound->z, sound->w);
}

int func_199130(Obj *o, int element, int kind, float *point, void *context, Obj *attacker, float damage)
{
    State *st = o->state;

    if (st->panel != 0) {
        func_1B2328(st->panel, element, kind, point, context, attacker);
        if (st->voice == 0)
            PlaySound(o, D_003A02F0, &st->voice);
    }
    if (o->mode == 0x16 || o->mode == 0x17)
        return 1;
    if (o->mode == 0xD || o->mode == 5 || o->mode == 6 || o->mode == 0xE || o->mode == 0x15) {
        if (st->phase != 1 && st->phase != 5) {
            st->shield -= damage;
            if (st->shield < 0.0f) {
                damage = -st->shield;
                st->shield = 0.0f;
            }
        }
        st->health -= damage;
        if (st->health < 0.0f)
            st->health = 0.0f;
        return 2;
    }
    if (st->phase != 1 && st->phase != 5) {
        st->shield -= damage;
        if (st->shield < 0.0f)
            st->shield = 0.0f;
        if (st->phase == 3 && st->shield <= 0.0f)
            func_199540(o, 5);
        return 1;
    }
    st->health -= damage;
    if (st->health < 0.0f)
        st->health = 0.0f;
    if (st->phase == 5) {
        if (st->health <= 0.0f) {
            func_199540(o, 0x16);
            return 3;
        }
        if (o->mode == 4 && kind != 0 && st->cooldown <= 0.0f)
            func_199540(o, 0x15);
    } else {
        if (st->health / D_0022DD30[func_027B98()] <= 0.66f)
            func_199540(o, 0xE);
        else if (kind != 0 && st->cooldown <= 0.0f)
            func_199540(o, 0xD);
    }
    return 2;
}
