/* RAC5 role
 * Symbol: func_0D48B8
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_001D1850 and calling func_0C0480 or resolves message 0x1A63 into
 *   D_001D749C once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_001D74A4
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_001D74AC. While the fade value is nonzero func_019D60 is called and the
 *   animation value D_001D74B0 advances by 0.25.
 * Evidence: func_127FB0 looks up a message string, func_1286F8 reports a
 *   blocked save (memory card busy), and func_0D4AB0 sets the timer
 *   D_001D74A0. The overlay drawing routine of the same module uses D_001D74A4
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0D5760
 */

/* LEVEL_24.REL:0x0D5760 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_001D74C8;
extern unsigned char *D_001FD2A8;
extern int D_001D749C;
extern unsigned char D_001D1850;
extern int D_001D74A0;
extern int D_001D74A4;
extern unsigned char D_001D74A8;
extern unsigned char D_001D74A9;
extern int D_001D74AC;
extern float D_001D74B0;

extern void func_024E00(int index, unsigned char value, unsigned char bit);
extern int func_1289C0(int unused);
extern int func_128858(void);
extern int func_1292E8(void);
extern void func_128870(void);
extern int func_025B10(void);
extern int func_018E58(int a);
extern unsigned int func_0D1288(void);
extern int func_0B55F0(void);
extern void func_0C0480(void);
extern char *func_127FB0(int key);
extern long long func_0D1610(int value);
extern int func_1286F8(int unused);
extern int func_1288E0(int unused);
extern void func_0D4820(void);
extern int func_0D4AB0(unsigned char value);
extern void func_019D60(void);

static __inline__ void RequestSaveScreen(void)
{
    D_001D1850 = 1;
    func_0C0480();
}

void func_0D48B8(void)
{
    if (D_001D74C8 != 0) {
        D_001D74C8 = D_001D74C8 - 1;
        return;
    }
    if (D_001FD2A8[0x15148] == 0) {
        func_024E00(0x91, 1, 0);
    }
    if (func_1289C0(0) != 0 && ((int (*)(int unused))func_128858)(0) != 0 && func_1292E8() == 0) {
        func_128870();
        if (func_025B10() == 0) {
            if (func_018E58(6) == 0) {
                RequestSaveScreen();
            } else if (func_0D1288() == 0 && func_0B55F0() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_001D749C == 0) {
        D_001D749C = (int)func_127FB0(0x1A63);
    }
    if (func_0D1610(D_001D749C) != 0 || (func_1286F8(0) != 0 && func_1288E0(0) != 0)) {
        func_0D4820();
        func_0D4AB0(2);
    }
    if (D_001D74A0 != 0) {
        D_001D74A0 = D_001D74A0 - 1;
    }
    D_001D74A4 = D_001D74A0 == 0 ? D_001D74A4 - D_001D74A8 : D_001D74A4 + D_001D74A9;
    if (D_001D74A4 > D_001D74AC) {
        D_001D74A4 = D_001D74AC;
    }
    if (D_001D74A4 < 0) {
        D_001D74A4 = 0;
    }
    if (D_001D74A4 != 0) {
        func_019D60();
        D_001D74B0 = D_001D74B0 + (0.25f * STEP);
    }
}
