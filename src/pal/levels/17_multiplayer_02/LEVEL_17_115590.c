/* RAC5 role
 * Symbol: func_115590
 * Name: ResolveMatchOutcome
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Waits for both entries to set bit 1. If fewer than two also have bit 2 clear,
 *   reports the sole qualifying index or -1 for neither and starts a 75-frame transition.
 * Evidence: func_114CC0 saves the index used by the name caption. The masks suggest a
 *   winner and a draw, but the flag meanings are unconfirmed.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1167C8
 */
typedef struct {
    char pad_00[0x14];
    int w_14;
    char pad_18[0x4];
} Rec115E30;

extern Rec115E30 D_002D0CB8[];
extern void func_114CC0(int a);
extern void func_114B98(int a, int b, int c, int d);

int func_115590(void)
{
    unsigned int i;
    unsigned int a2;
    unsigned int cnt;
    int last;
    int v;

    cnt = 0;
    a2 = 0;
    i = 0;
    last = -1;
    for (; i < 2; i++) {
        v = D_002D0CB8[i].w_14;
        if (v & 2) {
            a2++;
        }
        if ((v & 6) == 2) {
            cnt++;
            last = i;
        }
    }
    if (a2 < 2) {
        return 0;
    }
    if (cnt >= 2) {
        return 0;
    }
    func_114CC0(last);
    func_114B98(1, 0, 75, 0);
    return 1;
}
