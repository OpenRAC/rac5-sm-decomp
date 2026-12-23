/* LEVEL_20:0x094B58 -- placement copy of LEVEL_01_0BB5D8.c: resets a shared state block, then runs two follow-up routines. */
typedef struct { int p0; int w04; int w08; int w0c; int w10; int w14; int w18; unsigned char b1c; unsigned char b1d; char p1[0xA]; int w28; char p2[0x2C]; int w58; } B;
extern B D_0019A1B0; extern int func_095C70(int); extern void func_094BB0(void); extern void func_0949A0(void);
void func_094B58(void)
{
    func_095C70(3);
    D_0019A1B0.w58 = 0; D_0019A1B0.w08 = 0; D_0019A1B0.w0c = 0; D_0019A1B0.w10 = 0; D_0019A1B0.w18 = 0; D_0019A1B0.w14 = 0; D_0019A1B0.w04 = 0; D_0019A1B0.b1c = 0; D_0019A1B0.b1d = 0;
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 10 of 22 words differ */ D_0019A1B0.w28 = 0; func_094BB0(); } while (0);
    func_0949A0();
}

/* RAC5 role
 * Symbol: func_094B58
 * Name: PAUSEMODE_InitAtGameResetData
 * Kind: descriptive
 * Subsystem: HUD / Pause mode
 * Confidence: high
 * Behavior: Puts the pause mode back to its start state. It makes screen 3
 *   the entry screen, clears eight words and two flag bytes of the pause
 *   mode record D_0019A1B0, sets two further words to 2 and empties the
 *   stack of pause screens.
 * Evidence: The function of Secret Agent Clank with the retail symbol
 *   PAUSEMODE_InitAtGameResetData__Fv has the same code, except for the
 *   call of func_094BB0 and one cleared word. func_095C70 and func_0949A0
 *   are PAUSEMODE_RefreshSetPauseModeEntryScreen and
 *   PAUSEMODE_ResetPauseStack there. The handler of game requests at
 *   LEVEL_01:0x01AA20 calls this function for request 1. The meaning of
 *   most single words is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x094B58; 20 complete USA placements
 *   share this behavior
 */
