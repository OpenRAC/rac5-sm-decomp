/* RAC5 role
 * Symbol: func_0E0810
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_0021A090 and calling func_0CC3D0 or resolves message 0x1A63 into
 *   D_0021FCDC once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_0021FCE4
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_0021FCEC. While the fade value is nonzero func_01B3F0 is called and the
 *   animation value D_0021FCF0 advances by 0.25.
 * Evidence: func_13E930 looks up a message string, func_13F078 reports a
 *   blocked save (memory card busy), and func_0E0A08 sets the timer
 *   D_0021FCE0. The overlay drawing routine of the same module uses D_0021FCE4
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0E1718
 */

/* LEVEL_04.REL:0x0E1718 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_0021FD08;
extern unsigned char *D_0024BBA8;
extern int D_0021FCDC;
extern unsigned char D_0021A090;
extern int D_0021FCE0;
extern int D_0021FCE4;
extern unsigned char D_0021FCE8;
extern unsigned char D_0021FCE9;
extern int D_0021FCEC;
extern float D_0021FCF0;

extern void func_027160(int index, unsigned char value, unsigned char bit);
extern int func_13F340(int unused);
extern int func_13F1D8(void);
extern int func_13FC68(void);
extern void func_13F1F0(void);
extern int func_027F40(void);
extern int func_01A4E8(int a);
extern unsigned int func_0DD1E0(void);
extern int func_0C1540(void);
extern void func_0CC3D0(void);
extern char *func_13E930(int key);
extern long long func_0DD568(int value);
extern int func_13F078(int unused);
extern int func_13F260(int unused);
extern void func_0E0778(void);
extern int func_0E0A08(unsigned char value);
extern void func_01B3F0(void);

static __inline__ void RequestSaveScreen(void)
{
    D_0021A090 = 1;
    func_0CC3D0();
}

void func_0E0810(void)
{
    if (D_0021FD08 != 0) {
        D_0021FD08 = D_0021FD08 - 1;
        return;
    }
    if (D_0024BBA8[0x15148] == 0) {
        func_027160(0x91, 1, 0);
    }
    if (func_13F340(0) != 0 && ((int (*)(int unused))func_13F1D8)(0) != 0 && func_13FC68() == 0) {
        func_13F1F0();
        if (func_027F40() == 0) {
            if (func_01A4E8(6) == 0) {
                RequestSaveScreen();
            } else if (func_0DD1E0() == 0 && func_0C1540() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_0021FCDC == 0) {
        D_0021FCDC = (int)func_13E930(0x1A63);
    }
    if (func_0DD568(D_0021FCDC) != 0 || (func_13F078(0) != 0 && func_13F260(0) != 0)) {
        func_0E0778();
        func_0E0A08(2);
    }
    if (D_0021FCE0 != 0) {
        D_0021FCE0 = D_0021FCE0 - 1;
    }
    D_0021FCE4 = D_0021FCE0 == 0 ? D_0021FCE4 - D_0021FCE8 : D_0021FCE4 + D_0021FCE9;
    if (D_0021FCE4 > D_0021FCEC) {
        D_0021FCE4 = D_0021FCEC;
    }
    if (D_0021FCE4 < 0) {
        D_0021FCE4 = 0;
    }
    if (D_0021FCE4 != 0) {
        func_01B3F0();
        D_0021FCF0 = D_0021FCF0 + (0.25f * STEP);
    }
}
