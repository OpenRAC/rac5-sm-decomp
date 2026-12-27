/* RAC5 role
 * Symbol: func_117450
 * Name: QueueDelayedPlayerNotices
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Waits for the shared delay to expire and a camera to be available and the
 *   match flag to clear. Sends a separate request for each player's object.
 * Evidence: func_000E40 must succeed and func_114388 must return zero. Both calls to
 *   func_0A38F8 use 0x1D6. The notice content is unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x118688
 */
extern int D_001B996C;
extern char *func_000E40(void);
extern int func_114388(void);
extern void *func_111AA0(int index);
extern void func_0A38F8(int slot, int a, int b, int c, int d, int e);
extern char D_00117638[];

void func_117450(void)
{
    unsigned int s0;
    int v;
    unsigned int d = 0xFFFFFFFF;

    if (D_001B996C != 0) {
        D_001B996C = D_001B996C - 1;
        return;
    }
    if (func_000E40() == 0) {
        return;
    }
    if (func_114388() != 0) {
        return;
    }
    for (s0 = 0; s0 < 2; s0++) {
        v = (int)(unsigned int)func_111AA0(s0);
        func_0A38F8(s0, (int)D_00117638, v, d, 2, 0x1D6);
    }
}
