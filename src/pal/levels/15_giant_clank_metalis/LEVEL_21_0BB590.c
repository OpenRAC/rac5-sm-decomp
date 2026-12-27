/* RAC5 role
 * Symbol: func_0BB590
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_00155850 and calling func_0A7200 or resolves message 0x1A63 into
 *   D_0015B49C once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_0015B4A4
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_0015B4AC. While the fade value is nonzero func_017958 is called and the
 *   animation value D_0015B4B0 advances by 0.25.
 * Evidence: func_0F1378 looks up a message string, func_0F1AC0 reports a
 *   blocked save (memory card busy), and func_0BB788 sets the timer
 *   D_0015B4A0. The overlay drawing routine of the same module uses D_0015B4A4
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0BC3F0
 */

/* LEVEL_21.REL:0x0BC3F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_0015B4C8;
extern unsigned char *D_00179528;
extern int D_0015B49C;
extern unsigned char D_00155850;
extern int D_0015B4A0;
extern int D_0015B4A4;
extern unsigned char D_0015B4A8;
extern unsigned char D_0015B4A9;
extern int D_0015B4AC;
extern float D_0015B4B0;

extern void func_0214C0(int index, unsigned char value, unsigned char bit);
extern int func_0F1D88(int unused);
extern int func_0F1C20(void);
extern int func_0F26B0(void);
extern void func_0F1C38(void);
extern int func_022190(void);
extern int func_016A50(int a);
extern unsigned int func_0B7F60(void);
extern int func_09C378(void);
extern void func_0A7200(void);
extern char *func_0F1378(int key);
extern long long func_0B82E8(int value);
extern int func_0F1AC0(int unused);
extern int func_0F1CA8(int unused);
extern void func_0BB4F8(void);
extern int func_0BB788(unsigned char value);
extern void func_017958(void);

static __inline__ void RequestSaveScreen(void)
{
    D_00155850 = 1;
    func_0A7200();
}

void func_0BB590(void)
{
    if (D_0015B4C8 != 0) {
        D_0015B4C8 = D_0015B4C8 - 1;
        return;
    }
    if (D_00179528[0x15148] == 0) {
        func_0214C0(0x91, 1, 0);
    }
    if (func_0F1D88(0) != 0 && ((int (*)(int unused))func_0F1C20)(0) != 0 && func_0F26B0() == 0) {
        func_0F1C38();
        if (func_022190() == 0) {
            if (func_016A50(6) == 0) {
                RequestSaveScreen();
            } else if (func_0B7F60() == 0 && func_09C378() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_0015B49C == 0) {
        D_0015B49C = (int)func_0F1378(0x1A63);
    }
    if (func_0B82E8(D_0015B49C) != 0 || (func_0F1AC0(0) != 0 && func_0F1CA8(0) != 0)) {
        func_0BB4F8();
        func_0BB788(2);
    }
    if (D_0015B4A0 != 0) {
        D_0015B4A0 = D_0015B4A0 - 1;
    }
    D_0015B4A4 = D_0015B4A0 == 0 ? D_0015B4A4 - D_0015B4A8 : D_0015B4A4 + D_0015B4A9;
    if (D_0015B4A4 > D_0015B4AC) {
        D_0015B4A4 = D_0015B4AC;
    }
    if (D_0015B4A4 < 0) {
        D_0015B4A4 = 0;
    }
    if (D_0015B4A4 != 0) {
        func_017958();
        D_0015B4B0 = D_0015B4B0 + (0.25f * STEP);
    }
}
