/* RAC5 role
 * Symbol: func_0DAD38
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_00219250 and calling func_0C69A0 or resolves message 0x1A63 into
 *   D_0021EE9C once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_0021EEA4
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_0021EEAC. While the fade value is nonzero func_01B4D8 is called and the
 *   animation value D_0021EEB0 advances by 0.25.
 * Evidence: func_130878 looks up a message string, func_130FC0 reports a
 *   blocked save (memory card busy), and func_0DAF30 sets the timer
 *   D_0021EEA0. The overlay drawing routine of the same module uses D_0021EEA4
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0DBC48
 */

/* LEVEL_03.REL:0x0DBC48 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_0021EEC8;
extern unsigned char *D_0024C228;
extern int D_0021EE9C;
extern unsigned char D_00219250;
extern int D_0021EEA0;
extern int D_0021EEA4;
extern unsigned char D_0021EEA8;
extern unsigned char D_0021EEA9;
extern int D_0021EEAC;
extern float D_0021EEB0;

extern void func_0273B0(int index, unsigned char value, unsigned char bit);
extern int func_131288(int unused);
extern int func_131120(void);
extern int func_131BB0(void);
extern void func_131138(void);
extern int func_0281B8(void);
extern int func_01A5D0(int a);
extern unsigned int func_0D7708(void);
extern int func_0BBB18(void);
extern void func_0C69A0(void);
extern char *func_130878(int key);
extern long long func_0D7A90(int value);
extern int func_130FC0(int unused);
extern int func_1311A8(int unused);
extern void func_0DACA0(void);
extern int func_0DAF30(unsigned char value);
extern void func_01B4D8(void);

static __inline__ void RequestSaveScreen(void)
{
    D_00219250 = 1;
    func_0C69A0();
}

void func_0DAD38(void)
{
    if (D_0021EEC8 != 0) {
        D_0021EEC8 = D_0021EEC8 - 1;
        return;
    }
    if (D_0024C228[0x15148] == 0) {
        func_0273B0(0x91, 1, 0);
    }
    if (func_131288(0) != 0 && ((int (*)(int unused))func_131120)(0) != 0 && func_131BB0() == 0) {
        func_131138();
        if (func_0281B8() == 0) {
            if (func_01A5D0(6) == 0) {
                RequestSaveScreen();
            } else if (func_0D7708() == 0 && func_0BBB18() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_0021EE9C == 0) {
        D_0021EE9C = (int)func_130878(0x1A63);
    }
    if (func_0D7A90(D_0021EE9C) != 0 || (func_130FC0(0) != 0 && func_1311A8(0) != 0)) {
        func_0DACA0();
        func_0DAF30(2);
    }
    if (D_0021EEA0 != 0) {
        D_0021EEA0 = D_0021EEA0 - 1;
    }
    D_0021EEA4 = D_0021EEA0 == 0 ? D_0021EEA4 - D_0021EEA8 : D_0021EEA4 + D_0021EEA9;
    if (D_0021EEA4 > D_0021EEAC) {
        D_0021EEA4 = D_0021EEAC;
    }
    if (D_0021EEA4 < 0) {
        D_0021EEA4 = 0;
    }
    if (D_0021EEA4 != 0) {
        func_01B4D8();
        D_0021EEB0 = D_0021EEB0 + (0.25f * STEP);
    }
}
