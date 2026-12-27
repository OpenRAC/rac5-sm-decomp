/* RAC5 role
 * Symbol: func_118428
 * Name: QueueDelayedPlayerNotices
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Waits for the shared delay to expire and a camera to be available and the
 *   match flag to clear. Sends a separate request for each player's object.
 * Evidence: func_000DD0 must succeed and func_1155E0 must return zero. Both calls to
 *   func_0A4900 use 0x1D6. The notice content is unclear.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x119660
 */
extern int D_001B84EC;
extern char *func_000DD0(void);
extern int func_1155E0(void);
extern void *func_112CE8(int index);
extern void func_0A4900(int slot, int a, int b, int c, int d, int e);
extern char D_00118648[];

void func_118428(void)
{
    unsigned int s0;
    int v;
    unsigned int d = 0xFFFFFFFF;

    if (D_001B84EC != 0) {
        D_001B84EC = D_001B84EC - 1;
        return;
    }
    if (func_000DD0() == 0) {
        return;
    }
    if (func_1155E0() != 0) {
        return;
    }
    for (s0 = 0; s0 < 2; s0++) {
        v = (int)(unsigned int)func_112CE8(s0);
        func_0A4900(s0, (int)D_00118648, v, d, 2, 0x1D6);
    }
}
