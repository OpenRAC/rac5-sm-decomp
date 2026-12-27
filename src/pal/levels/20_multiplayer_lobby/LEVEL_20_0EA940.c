/* RAC5 role
 * Symbol: func_118428
 * Name: QueueDelayedPlayerNotices
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Waits for the shared delay to expire and a camera to be available and the
 *   match flag to clear. Sends a separate request for each player's object.
 * Evidence: func_000D90 must succeed and func_0E7EE0 must return zero. Both calls to
 *   func_08EF78 use 0x1D6. The notice content is unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0EBB18
 */
extern int D_0011AB8C;
extern char *func_000D90(void);
extern int func_0E7EE0(void);
extern void *func_0E5858(int index);
extern void func_08EF78(int slot, int a, int b, int c, int d, int e);
extern char D_000EA9F0[];

void func_118428(void)
{
    unsigned int s0;
    int v;
    unsigned int d = 0xFFFFFFFF;

    if (D_0011AB8C != 0) {
        D_0011AB8C = D_0011AB8C - 1;
        return;
    }
    if (func_000D90() == 0) {
        return;
    }
    if (func_0E7EE0() != 0) {
        return;
    }
    for (s0 = 0; s0 < 2; s0++) {
        v = (int)(unsigned int)func_0E5858(s0);
        func_08EF78(s0, (int)D_000EA9F0, v, d, 2, 0x1D6);
    }
}
