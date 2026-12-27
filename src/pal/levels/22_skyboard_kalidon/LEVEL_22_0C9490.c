/* RAC5 role
 * Symbol: func_0C9490
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_0015FF50 and calling func_0B5068 or resolves message 0x1A63 into
 *   D_00165B9C once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_00165BA4
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_00165BAC. While the fade value is nonzero func_017D88 is called and the
 *   animation value D_00165BB0 advances by 0.25.
 * Evidence: func_109980 looks up a message string, func_10A0C8 reports a
 *   blocked save (memory card busy), and func_0C9688 sets the timer
 *   D_00165BA0. The overlay drawing routine of the same module uses D_00165BA4
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0CA330
 */

/* LEVEL_22.REL:0x0CA330 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_00165BC8;
extern unsigned char *D_00182FA8;
extern int D_00165B9C;
extern unsigned char D_0015FF50;
extern int D_00165BA0;
extern int D_00165BA4;
extern unsigned char D_00165BA8;
extern unsigned char D_00165BA9;
extern int D_00165BAC;
extern float D_00165BB0;

extern void func_021E60(int index, unsigned char value, unsigned char bit);
extern int func_10A390(int unused);
extern int func_10A228(void);
extern int func_10ACB8(void);
extern void func_10A240(void);
extern int func_022B70(void);
extern int func_016E80(int a);
extern unsigned int func_0C5E60(void);
extern int func_0AA1D8(void);
extern void func_0B5068(void);
extern char *func_109980(int key);
extern long long func_0C61E8(int value);
extern int func_10A0C8(int unused);
extern int func_10A2B0(int unused);
extern void func_0C93F8(void);
extern int func_0C9688(unsigned char value);
extern void func_017D88(void);

static __inline__ void RequestSaveScreen(void)
{
    D_0015FF50 = 1;
    func_0B5068();
}

void func_0C9490(void)
{
    if (D_00165BC8 != 0) {
        D_00165BC8 = D_00165BC8 - 1;
        return;
    }
    if (D_00182FA8[0x15148] == 0) {
        func_021E60(0x91, 1, 0);
    }
    if (func_10A390(0) != 0 && ((int (*)(int unused))func_10A228)(0) != 0 && func_10ACB8() == 0) {
        func_10A240();
        if (func_022B70() == 0) {
            if (func_016E80(6) == 0) {
                RequestSaveScreen();
            } else if (func_0C5E60() == 0 && func_0AA1D8() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_00165B9C == 0) {
        D_00165B9C = (int)func_109980(0x1A63);
    }
    if (func_0C61E8(D_00165B9C) != 0 || (func_10A0C8(0) != 0 && func_10A2B0(0) != 0)) {
        func_0C93F8();
        func_0C9688(2);
    }
    if (D_00165BA0 != 0) {
        D_00165BA0 = D_00165BA0 - 1;
    }
    D_00165BA4 = D_00165BA0 == 0 ? D_00165BA4 - D_00165BA8 : D_00165BA4 + D_00165BA9;
    if (D_00165BA4 > D_00165BAC) {
        D_00165BA4 = D_00165BAC;
    }
    if (D_00165BA4 < 0) {
        D_00165BA4 = 0;
    }
    if (D_00165BA4 != 0) {
        func_017D88();
        D_00165BB0 = D_00165BB0 + (0.25f * STEP);
    }
}
