/* RAC5 role
 * Symbol: func_118DD0
 * Name: QueueDelayedPlayerNotices
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Waits for the shared delay to expire and a camera to be available and the
 *   match flag to clear. Sends a separate request for each player's object.
 * Evidence: func_000DD0 must succeed and func_115D58 must return zero. Both calls to
 *   func_0A4178 use 0x1D6. The notice content is unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x11A008
 */
extern int D_001B9664;
extern char *func_000DD0(void);
extern int func_115D58(void);
extern void *func_113490(int index);
extern void func_0A4178(int slot, int a, int b, int c, int d, int e);
extern char D_00118FB8[];

void func_118DD0(void)
{
    unsigned int s0;
    int v;
    unsigned int d = 0xFFFFFFFF;

    if (D_001B9664 != 0) {
        D_001B9664 = D_001B9664 - 1;
        return;
    }
    if (func_000DD0() == 0) {
        return;
    }
    if (func_115D58() != 0) {
        return;
    }
    for (s0 = 0; s0 < 2; s0++) {
        v = (int)(unsigned int)func_113490(s0);
        func_0A4178(s0, (int)D_00118FB8, v, d, 2, 0x1D6);
    }
}
