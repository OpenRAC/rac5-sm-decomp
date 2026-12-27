/* RAC5 role
 * Symbol: func_0DAF50
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_00200BD0 and calling func_0C6BB8 or resolves message 0x1A63 into
 *   D_0020681C once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_00206824
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_0020682C. While the fade value is nonzero func_01B770 is called and the
 *   animation value D_00206830 advances by 0.25.
 * Evidence: func_1324B0 looks up a message string, func_132BF8 reports a
 *   blocked save (memory card busy), and func_0DB148 sets the timer
 *   D_00206820. The overlay drawing routine of the same module uses D_00206824
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0DBE60
 */

/* LEVEL_01.REL:0x0DBE60 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_00206848;
extern unsigned char *D_002313A8;
extern int D_0020681C;
extern unsigned char D_00200BD0;
extern int D_00206820;
extern int D_00206824;
extern unsigned char D_00206828;
extern unsigned char D_00206829;
extern int D_0020682C;
extern float D_00206830;

extern void func_0274D0(int index, unsigned char value, unsigned char bit);
extern int func_132EC0(int unused);
extern int func_132D58(void);
extern int func_1337E8(void);
extern void func_132D70(void);
extern int func_0282D8(void);
extern int func_01A868(int a);
extern unsigned int func_0D7920(void);
extern int func_0BBD30(void);
extern void func_0C6BB8(void);
extern char *func_1324B0(int key);
extern long long func_0D7CA8(int value);
extern int func_132BF8(int unused);
extern int func_132DE0(int unused);
extern void func_0DAEB8(void);
extern int func_0DB148(unsigned char value);
extern void func_01B770(void);

static __inline__ void RequestSaveScreen(void)
{
    D_00200BD0 = 1;
    func_0C6BB8();
}

void func_0DAF50(void)
{
    if (D_00206848 != 0) {
        D_00206848 = D_00206848 - 1;
        return;
    }
    if (D_002313A8[0x15148] == 0) {
        func_0274D0(0x91, 1, 0);
    }
    if (func_132EC0(0) != 0 && ((int (*)(int unused))func_132D58)(0) != 0 && func_1337E8() == 0) {
        func_132D70();
        if (func_0282D8() == 0) {
            if (func_01A868(6) == 0) {
                RequestSaveScreen();
            } else if (func_0D7920() == 0 && func_0BBD30() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_0020681C == 0) {
        D_0020681C = (int)func_1324B0(0x1A63);
    }
    if (func_0D7CA8(D_0020681C) != 0 || (func_132BF8(0) != 0 && func_132DE0(0) != 0)) {
        func_0DAEB8();
        func_0DB148(2);
    }
    if (D_00206820 != 0) {
        D_00206820 = D_00206820 - 1;
    }
    D_00206824 = D_00206820 == 0 ? D_00206824 - D_00206828 : D_00206824 + D_00206829;
    if (D_00206824 > D_0020682C) {
        D_00206824 = D_0020682C;
    }
    if (D_00206824 < 0) {
        D_00206824 = 0;
    }
    if (D_00206824 != 0) {
        func_01B770();
        D_00206830 = D_00206830 + (0.25f * STEP);
    }
}
