/* RAC5 role
 * Symbol: func_0DC390
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_00209BD0 and calling func_0C7F30 or resolves message 0x1A63 into
 *   D_0020F81C once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_0020F824
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_0020F82C. While the fade value is nonzero func_01ADF0 is called and the
 *   animation value D_0020F830 advances by 0.25.
 * Evidence: func_130310 looks up a message string, func_130A58 reports a
 *   blocked save (memory card busy), and func_0DC588 sets the timer
 *   D_0020F820. The overlay drawing routine of the same module uses D_0020F824
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0DD2A0
 */

/* LEVEL_10.REL:0x0DD2A0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_0020F848;
extern unsigned char *D_0023A7A8;
extern int D_0020F81C;
extern unsigned char D_00209BD0;
extern int D_0020F820;
extern int D_0020F824;
extern unsigned char D_0020F828;
extern unsigned char D_0020F829;
extern int D_0020F82C;
extern float D_0020F830;

extern void func_026DB0(int index, unsigned char value, unsigned char bit);
extern int func_130D20(int unused);
extern int func_130BB8(void);
extern int func_131668(void);
extern void func_130BD0(void);
extern int func_027BE0(void);
extern int func_019EE8(int a);
extern unsigned int func_0D8D60(void);
extern int func_0BD078(void);
extern void func_0C7F30(void);
extern char *func_130310(int key);
extern long long func_0D90E8(int value);
extern int func_130A58(int unused);
extern int func_130C40(int unused);
extern void func_0DC2F8(void);
extern int func_0DC588(unsigned char value);
extern void func_01ADF0(void);

static __inline__ void RequestSaveScreen(void)
{
    D_00209BD0 = 1;
    func_0C7F30();
}

void func_0DC390(void)
{
    if (D_0020F848 != 0) {
        D_0020F848 = D_0020F848 - 1;
        return;
    }
    if (D_0023A7A8[0x15148] == 0) {
        func_026DB0(0x91, 1, 0);
    }
    if (func_130D20(0) != 0 && ((int (*)(int unused))func_130BB8)(0) != 0 && func_131668() == 0) {
        func_130BD0();
        if (func_027BE0() == 0) {
            if (func_019EE8(6) == 0) {
                RequestSaveScreen();
            } else if (func_0D8D60() == 0 && func_0BD078() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_0020F81C == 0) {
        D_0020F81C = (int)func_130310(0x1A63);
    }
    if (func_0D90E8(D_0020F81C) != 0 || (func_130A58(0) != 0 && func_130C40(0) != 0)) {
        func_0DC2F8();
        func_0DC588(2);
    }
    if (D_0020F820 != 0) {
        D_0020F820 = D_0020F820 - 1;
    }
    D_0020F824 = D_0020F820 == 0 ? D_0020F824 - D_0020F828 : D_0020F824 + D_0020F829;
    if (D_0020F824 > D_0020F82C) {
        D_0020F824 = D_0020F82C;
    }
    if (D_0020F824 < 0) {
        D_0020F824 = 0;
    }
    if (D_0020F824 != 0) {
        func_01ADF0();
        D_0020F830 = D_0020F830 + (0.25f * STEP);
    }
}
