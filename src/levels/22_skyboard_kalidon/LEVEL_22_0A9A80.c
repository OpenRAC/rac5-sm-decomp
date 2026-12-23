/* LEVEL_22:0x0A9A80 -- placement copy of LEVEL_01_0BB5D8.c: resets a shared state block, then runs two follow-up routines. */
typedef struct { int p0; int w04; int w08; int w0c; int w10; int w14; int w18; unsigned char b1c; unsigned char b1d; char p1[0xA]; int w28; char p2[0x2C]; int w58; } B;
extern B D_0027E5F0; extern int func_0AA7E0(int); extern void func_0A9AD8(void); extern void func_0A98C8(void);
void func_0A9A80(void)
{
    func_0AA7E0(3);
    D_0027E5F0.w58 = 0; D_0027E5F0.w08 = 0; D_0027E5F0.w0c = 0; D_0027E5F0.w10 = 0; D_0027E5F0.w18 = 0; D_0027E5F0.w14 = 0; D_0027E5F0.w04 = 0; D_0027E5F0.b1c = 0; D_0027E5F0.b1d = 0;
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 10 of 22 words differ */ D_0027E5F0.w28 = 0; func_0A9AD8(); } while (0);
    func_0A98C8();
}

/* RAC5 role
 * Symbol: func_0A9A80
 * Name: PAUSEMODE_InitAtGameResetData
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Puts the pause mode back to its start state. It makes screen 3
 *   the entry screen, clears eight words and two flag bytes of the pause
 *   mode record D_0027E5F0, sets two further words to 2 and empties the
 *   stack of pause screens.
 * Evidence: The function of Secret Agent Clank with the retail symbol
 *   PAUSEMODE_InitAtGameResetData__Fv has the same code, except for the
 *   call of func_0A9AD8 and one cleared word. func_0AA7E0 and func_0A98C8
 *   are PAUSEMODE_RefreshSetPauseModeEntryScreen and
 *   PAUSEMODE_ResetPauseStack there. The handler of game requests at
 *   LEVEL_01:0x01AA20 calls this function for request 1. The meaning of
 *   most single words is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A9A80; 20 complete USA placements
 *   share this behavior
 */
