/* RAC5 role
 * Symbol: func_117DD8
 * Name: QueueDelayedPlayerNotices
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Waits for the shared delay to expire and a camera to be available and the
 *   match flag to clear. Sends a separate request for each player's object.
 * Evidence: func_000DD0 must succeed and func_114D40 must return zero. Both calls to
 *   func_0A3DE0 use 0x1D6. The notice content is unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x119010
 */
extern int D_001ABAE4;
extern char *func_000DD0(void);
extern int func_114D40(void);
extern void *func_112478(int index);
extern void func_0A3DE0(int slot, int a, int b, int c, int d, int e);
extern char D_00117FC0[];

void func_117DD8(void)
{
    unsigned int s0;
    int v;
    unsigned int d = 0xFFFFFFFF;

    if (D_001ABAE4 != 0) {
        D_001ABAE4 = D_001ABAE4 - 1;
        return;
    }
    if (func_000DD0() == 0) {
        return;
    }
    if (func_114D40() != 0) {
        return;
    }
    for (s0 = 0; s0 < 2; s0++) {
        v = (int)(unsigned int)func_112478(s0);
        func_0A3DE0(s0, (int)D_00117FC0, v, d, 2, 0x1D6);
    }
}
