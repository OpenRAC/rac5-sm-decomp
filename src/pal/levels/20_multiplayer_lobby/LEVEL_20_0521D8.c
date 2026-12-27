/* RAC5 role
 * Symbol: func_0521D8
 * Name: BeginHookSwing
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Keeps the current target or looks for one ahead of the player. If successful,
 *   switches action flags and sets a motion parameter to about 0.192.
 * Evidence: FindTargetInFront can return zero, skipping all three setup calls. On success
 *   UpdateHookSwing advances the hook line.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x052298
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int func_051C40(char *o, int z);
extern void func_0F7A30(void *p);
extern void func_053A00(char *o);
extern void func_052378(char *o);
extern void func_052260(char *o);

void func_0521D8(char *o)
{
    int v;

    if (*(int *)(o + 0xB8C) == 0) {
        v = func_051C40(o, 0);
        *(int *)(o + 0xB8C) = v;
        if (v == 0) {
            return;
        }
    }
    if (*(void **)(o + 0x5AC) != 0) {
        func_0F7A30(*(void **)(o + 0x5AC));
    }
    *(unsigned char *)(o + 0xBCB) = 0;
    *(unsigned char *)(o + 0x9CF) = 1;
    *(float *)(o + 0xFC4) = (0.13333334f * STEP * STEP);
    func_053A00(o);
    func_052378(o);
    func_052260(o);
}
