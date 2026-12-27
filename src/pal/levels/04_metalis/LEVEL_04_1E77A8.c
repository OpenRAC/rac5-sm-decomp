/* RAC5 role
 * Symbol: func_1E77A8
 * Name: SetArrivalDelay
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Adjusts the shared count when leaving or entering state zero. Selects a
 *   random wait of 125 to 249 frames for state zero or five to eleven for state two.
 * Evidence: SetArrivalEffectState calls this routine. The old state controls the
 *   decrement and the new state controls the increment.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1E8C50
 */
extern int rand(void);
extern int D_0022286C;

struct Ent { char p0[0x29]; unsigned char f29; char p1[0x2C - 0x2A]; int f2C; };

void func_1E77A8(struct Ent *a0, int a1)
{
    if (a0->f29 == 0) {
        D_0022286C = D_0022286C - 1;
    }
    a0->f29 = a1;
    if (a1 == 0) {
        D_0022286C = D_0022286C + 1;
    }
    switch (a1) {
    case 2:
        a0->f2C = rand() % 7 + 5;
        break;
    case 0:
        a0->f2C = rand() % 0x7D + 0x7D;
        break;
    }
}
