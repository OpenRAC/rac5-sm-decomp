/* RAC5 role
 * Symbol: func_0E5F20
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_00249A90 and calling func_0D1AE0 or resolves message 0x1A63 into
 *   D_0024F6DC once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_0024F6E4
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_0024F6EC. While the fade value is nonzero func_01C0E8 is called and the
 *   animation value D_0024F6F0 advances by 0.25.
 * Evidence: func_1439E8 looks up a message string, func_144130 reports a
 *   blocked save (memory card busy), and func_0E6118 sets the timer
 *   D_0024F6E0. The overlay drawing routine of the same module uses D_0024F6E4
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0E6E28
 */

/* LEVEL_08.REL:0x0E6E28 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_0024F708;
extern unsigned char *D_00280628;
extern int D_0024F6DC;
extern unsigned char D_00249A90;
extern int D_0024F6E0;
extern int D_0024F6E4;
extern unsigned char D_0024F6E8;
extern unsigned char D_0024F6E9;
extern int D_0024F6EC;
extern float D_0024F6F0;

extern void func_027AF8(int index, unsigned char value, unsigned char bit);
extern int func_1443F8(int unused);
extern int func_144290(void);
extern int func_144D20(void);
extern void func_1442A8(void);
extern int func_028900(void);
extern int func_01B1E0(int a);
extern unsigned int func_0E28F0(void);
extern int func_0C6C50(void);
extern void func_0D1AE0(void);
extern char *func_1439E8(int key);
extern long long func_0E2C78(int value);
extern int func_144130(int unused);
extern int func_144318(int unused);
extern void func_0E5E88(void);
extern int func_0E6118(unsigned char value);
extern void func_01C0E8(void);

static __inline__ void RequestSaveScreen(void)
{
    D_00249A90 = 1;
    func_0D1AE0();
}

void func_0E5F20(void)
{
    if (D_0024F708 != 0) {
        D_0024F708 = D_0024F708 - 1;
        return;
    }
    if (D_00280628[0x15148] == 0) {
        func_027AF8(0x91, 1, 0);
    }
    if (func_1443F8(0) != 0 && ((int (*)(int unused))func_144290)(0) != 0 && func_144D20() == 0) {
        func_1442A8();
        if (func_028900() == 0) {
            if (func_01B1E0(6) == 0) {
                RequestSaveScreen();
            } else if (func_0E28F0() == 0 && func_0C6C50() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_0024F6DC == 0) {
        D_0024F6DC = (int)func_1439E8(0x1A63);
    }
    if (func_0E2C78(D_0024F6DC) != 0 || (func_144130(0) != 0 && func_144318(0) != 0)) {
        func_0E5E88();
        func_0E6118(2);
    }
    if (D_0024F6E0 != 0) {
        D_0024F6E0 = D_0024F6E0 - 1;
    }
    D_0024F6E4 = D_0024F6E0 == 0 ? D_0024F6E4 - D_0024F6E8 : D_0024F6E4 + D_0024F6E9;
    if (D_0024F6E4 > D_0024F6EC) {
        D_0024F6E4 = D_0024F6EC;
    }
    if (D_0024F6E4 < 0) {
        D_0024F6E4 = 0;
    }
    if (D_0024F6E4 != 0) {
        func_01C0E8();
        D_0024F6F0 = D_0024F6F0 + (0.25f * STEP);
    }
}
