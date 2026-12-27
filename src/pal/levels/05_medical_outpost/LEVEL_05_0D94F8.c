/* RAC5 role
 * Symbol: func_0D94F8
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_001EFF50 and calling func_0C5160 or resolves message 0x1A63 into
 *   D_001F5B9C once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_001F5BA4
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_001F5BAC. While the fade value is nonzero func_01AD08 is called and the
 *   animation value D_001F5BB0 advances by 0.25.
 * Evidence: func_12DE28 looks up a message string, func_12E570 reports a
 *   blocked save (memory card busy), and func_0D96F0 sets the timer
 *   D_001F5BA0. The overlay drawing routine of the same module uses D_001F5BA4
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0DA3F8
 */

/* LEVEL_05.REL:0x0DA3F8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_001F5BC8;
extern unsigned char *D_0021D0A8;
extern int D_001F5B9C;
extern unsigned char D_001EFF50;
extern int D_001F5BA0;
extern int D_001F5BA4;
extern unsigned char D_001F5BA8;
extern unsigned char D_001F5BA9;
extern int D_001F5BAC;
extern float D_001F5BB0;

extern void func_026210(int index, unsigned char value, unsigned char bit);
extern int func_12E838(int unused);
extern int func_12E6D0(void);
extern int func_12F160(void);
extern void func_12E6E8(void);
extern int func_0270F0(void);
extern int func_019E00(int a);
extern unsigned int func_0D5EC8(void);
extern int func_0BA2D8(void);
extern void func_0C5160(void);
extern char *func_12DE28(int key);
extern long long func_0D6250(int value);
extern int func_12E570(int unused);
extern int func_12E758(int unused);
extern void func_0D9460(void);
extern int func_0D96F0(unsigned char value);
extern void func_01AD08(void);

static __inline__ void RequestSaveScreen(void)
{
    D_001EFF50 = 1;
    func_0C5160();
}

void func_0D94F8(void)
{
    if (D_001F5BC8 != 0) {
        D_001F5BC8 = D_001F5BC8 - 1;
        return;
    }
    if (D_0021D0A8[0x15148] == 0) {
        func_026210(0x91, 1, 0);
    }
    if (func_12E838(0) != 0 && ((int (*)(int unused))func_12E6D0)(0) != 0 && func_12F160() == 0) {
        func_12E6E8();
        if (func_0270F0() == 0) {
            if (func_019E00(6) == 0) {
                RequestSaveScreen();
            } else if (func_0D5EC8() == 0 && func_0BA2D8() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_001F5B9C == 0) {
        D_001F5B9C = (int)func_12DE28(0x1A63);
    }
    if (func_0D6250(D_001F5B9C) != 0 || (func_12E570(0) != 0 && func_12E758(0) != 0)) {
        func_0D9460();
        func_0D96F0(2);
    }
    if (D_001F5BA0 != 0) {
        D_001F5BA0 = D_001F5BA0 - 1;
    }
    D_001F5BA4 = D_001F5BA0 == 0 ? D_001F5BA4 - D_001F5BA8 : D_001F5BA4 + D_001F5BA9;
    if (D_001F5BA4 > D_001F5BAC) {
        D_001F5BA4 = D_001F5BAC;
    }
    if (D_001F5BA4 < 0) {
        D_001F5BA4 = 0;
    }
    if (D_001F5BA4 != 0) {
        func_01AD08();
        D_001F5BB0 = D_001F5BB0 + (0.25f * STEP);
    }
}
