/* RAC5 role
 * Symbol: func_1B5228
 * Name: UpdateMeleeAttack
 * Kind: inferred
 * Subsystem: Enemy / Melee attack
 * Confidence: medium
 * Behavior: Updates an attack state. While the animation phase is between
 *   0.5667 and 0.7 it tests whether the player is in front of the object and
 *   within reach, and if so applies a hit with a strength from a table indexed
 *   by level and by a game flag. When the animation is finished it chooses the
 *   next state and requests it, state 15 instead of 14.
 * Evidence: func_014DA0 checks height, distance and facing towards the
 *   reference point, func_01AE10 passes a hit to the method table of the
 *   global player object, and func_1B4470 returns the next state. That
 *   D_0022ED80 holds damage values is inferred.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B5228; one complete USA placement
 */

/* LEVEL_02.REL:0x1B5228 */
typedef struct Obj {
    char pad0[0x20];
    float dir20[4];
    float pos30[4];
    char pad40[5];
    unsigned char state45;
} Obj;
typedef struct {
    char pad0[0x20];
    float values[1][4][4];
} Table;
extern Table D_0022ED80;
extern int D_0022F770;
extern float func_083378(void *o);
extern void func_014DA0(Obj *o, float, float, float);
extern int func_028A78(void);
extern int func_01AE10(int a, int b, float *pos, int c, int d, float unused, float dy);
extern int func_0833A0(Obj *o, int a);
extern int func_1B4470(Obj *o);
extern void func_1B3F68(Obj *o, unsigned char state, unsigned char next);

void func_1B5228(Obj *o)
{
    float t = func_083378(o);
    int idx;
    Table *table;

    if (t >= 0.56666666f && t < 0.7f && ((int (*)(Obj *o, float a, float b, float c))func_014DA0)(o, 1.0f, 2.0f, 0.7f) != 0) {
        table = &D_0022ED80;
        idx = func_028A78();
        func_01AE10(2, 1, o->pos30, (int)o->dir20, (int)o, table->values[D_0022F770 - 1][idx][0], 0.5f);
    }
    if (func_0833A0(o, 0) != 0) {
        int next = func_1B4470(o);
        if (next == 0xE)
            func_1B3F68(o, o->state45, 0xF);
        else
            func_1B3F68(o, o->state45, next);
    }
}
