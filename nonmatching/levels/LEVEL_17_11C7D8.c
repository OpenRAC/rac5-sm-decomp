/* USA LEVEL_17:11C7D8, 276-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler r5900-mfc1 (retail has no nop after mfc1); options: default.
 * Compiled 272 bytes: first difference +0x2C. No matching credit.
 * Remaining issue: the fade floor. Retail keeps a zero in a register set before the loop,
 * stores the decremented fade, then compares it with that register and stores zero when
 * it is below; ours tests the sign directly (one word shorter, the hoisted registers shift
 * by one). A conditional expression gives the hoisted zero but a conditional move; an
 * explicit boolean and the other profiles keep the sign test.
 * Reopen with a source form that compares the fade against a loop-invariant value.
 */

/* LEVEL_17:0x11C7D8 -- per-frame pulse for two players: while a player's pulse counter runs, its value swings between 34 and 204 at a rate set by the shared and per-player periods, and the shown value follows it; once the counter is spent the shown value fades out by 8 a frame. */
extern int D_001ABB58[2];
extern int D_001ABB60[2];
extern unsigned char D_001ABB68[2];
extern float D_001ABB70[2];
extern float D_001ABB78;
extern int D_001ABB88[2];

void func_11C7D8(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_001ABB88[i] != 0) {
            D_001ABB88[i]--;
            if (D_001ABB68[i] != 0) {
                D_001ABB60[i] += (int)(D_001ABB78 / D_001ABB70[i] * 8.0f);
                if (D_001ABB60[i] > 204) {
                    D_001ABB68[i] = 0;
                    D_001ABB60[i] = 204;
                }
            } else {
                D_001ABB60[i] -= (int)(D_001ABB78 / D_001ABB70[i] * 8.0f);
                if (D_001ABB60[i] < 34) {
                    D_001ABB68[i] = 1;
                    D_001ABB60[i] = 34;
                }
            }
            D_001ABB58[i] = D_001ABB60[i];
        } else {
            D_001ABB58[i] -= 8;
            if (D_001ABB58[i] < 0)
                D_001ABB58[i] = 0;
        }
    }
}
