/* RAC5 role
 * Symbol: func_0D8200
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_001EA9D0 and calling func_0C3E68 or resolves message 0x1A63 into
 *   D_001F061C once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_001F0624
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_001F062C. While the fade value is nonzero func_01AB60 is called and the
 *   animation value D_001F0630 advances by 0.25.
 * Evidence: func_12B448 looks up a message string, func_12BB90 reports a
 *   blocked save (memory card busy), and func_0D83F8 sets the timer
 *   D_001F0620. The overlay drawing routine of the same module uses D_001F0624
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0D9110
 */

/* LEVEL_09.REL:0x0D9110 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_001F0648;
extern unsigned char *D_00218B28;
extern int D_001F061C;
extern unsigned char D_001EA9D0;
extern int D_001F0620;
extern int D_001F0624;
extern unsigned char D_001F0628;
extern unsigned char D_001F0629;
extern int D_001F062C;
extern float D_001F0630;

extern void func_0264D8(int index, unsigned char value, unsigned char bit);
extern int func_12BE58(int unused);
extern int func_12BCF0(void);
extern int func_12C780(void);
extern void func_12BD08(void);
extern int func_0272E0(void);
extern int func_019C58(int a);
extern unsigned int func_0D4BD0(void);
extern int func_0B8FE0(void);
extern void func_0C3E68(void);
extern char *func_12B448(int key);
extern long long func_0D4F58(int value);
extern int func_12BB90(int unused);
extern int func_12BD78(int unused);
extern void func_0D8168(void);
extern int func_0D83F8(unsigned char value);
extern void func_01AB60(void);

static __inline__ void RequestSaveScreen(void)
{
    D_001EA9D0 = 1;
    func_0C3E68();
}

void func_0D8200(void)
{
    if (D_001F0648 != 0) {
        D_001F0648 = D_001F0648 - 1;
        return;
    }
    if (D_00218B28[0x15148] == 0) {
        func_0264D8(0x91, 1, 0);
    }
    if (func_12BE58(0) != 0 && ((int (*)(int unused))func_12BCF0)(0) != 0 && func_12C780() == 0) {
        func_12BD08();
        if (func_0272E0() == 0) {
            if (func_019C58(6) == 0) {
                RequestSaveScreen();
            } else if (func_0D4BD0() == 0 && func_0B8FE0() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_001F061C == 0) {
        D_001F061C = (int)func_12B448(0x1A63);
    }
    if (func_0D4F58(D_001F061C) != 0 || (func_12BB90(0) != 0 && func_12BD78(0) != 0)) {
        func_0D8168();
        func_0D83F8(2);
    }
    if (D_001F0620 != 0) {
        D_001F0620 = D_001F0620 - 1;
    }
    D_001F0624 = D_001F0620 == 0 ? D_001F0624 - D_001F0628 : D_001F0624 + D_001F0629;
    if (D_001F0624 > D_001F062C) {
        D_001F0624 = D_001F062C;
    }
    if (D_001F0624 < 0) {
        D_001F0624 = 0;
    }
    if (D_001F0624 != 0) {
        func_01AB60();
        D_001F0630 = D_001F0630 + (0.25f * STEP);
    }
}
