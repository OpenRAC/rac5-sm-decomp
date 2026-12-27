/* RAC5 role
 * Symbol: func_0D5850
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_001EFAD0 and calling func_0C14B8 or resolves message 0x1A63 into
 *   D_001F571C once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_001F5724
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_001F572C. While the fade value is nonzero func_019F70 is called and the
 *   animation value D_001F5730 advances by 0.25.
 * Evidence: func_128B80 looks up a message string, func_1292C8 reports a
 *   blocked save (memory card busy), and func_0D5A48 sets the timer
 *   D_001F5720. The overlay drawing routine of the same module uses D_001F5724
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0D6750
 */

/* LEVEL_06.REL:0x0D6750 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_001F5748;
extern unsigned char *D_0021E128;
extern int D_001F571C;
extern unsigned char D_001EFAD0;
extern int D_001F5720;
extern int D_001F5724;
extern unsigned char D_001F5728;
extern unsigned char D_001F5729;
extern int D_001F572C;
extern float D_001F5730;

extern void func_025980(int index, unsigned char value, unsigned char bit);
extern int func_129590(int unused);
extern int func_129428(void);
extern int func_129EB8(void);
extern void func_129440(void);
extern int func_026888(void);
extern int func_019068(int a);
extern unsigned int func_0D2220(void);
extern int func_0B6630(void);
extern void func_0C14B8(void);
extern char *func_128B80(int key);
extern long long func_0D25A8(int value);
extern int func_1292C8(int unused);
extern int func_1294B0(int unused);
extern void func_0D57B8(void);
extern int func_0D5A48(unsigned char value);
extern void func_019F70(void);

static __inline__ void RequestSaveScreen(void)
{
    D_001EFAD0 = 1;
    func_0C14B8();
}

void func_0D5850(void)
{
    if (D_001F5748 != 0) {
        D_001F5748 = D_001F5748 - 1;
        return;
    }
    if (D_0021E128[0x15148] == 0) {
        func_025980(0x91, 1, 0);
    }
    if (func_129590(0) != 0 && ((int (*)(int unused))func_129428)(0) != 0 && func_129EB8() == 0) {
        func_129440();
        if (func_026888() == 0) {
            if (func_019068(6) == 0) {
                RequestSaveScreen();
            } else if (func_0D2220() == 0 && func_0B6630() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_001F571C == 0) {
        D_001F571C = (int)func_128B80(0x1A63);
    }
    if (func_0D25A8(D_001F571C) != 0 || (func_1292C8(0) != 0 && func_1294B0(0) != 0)) {
        func_0D57B8();
        func_0D5A48(2);
    }
    if (D_001F5720 != 0) {
        D_001F5720 = D_001F5720 - 1;
    }
    D_001F5724 = D_001F5720 == 0 ? D_001F5724 - D_001F5728 : D_001F5724 + D_001F5729;
    if (D_001F5724 > D_001F572C) {
        D_001F5724 = D_001F572C;
    }
    if (D_001F5724 < 0) {
        D_001F5724 = 0;
    }
    if (D_001F5724 != 0) {
        func_019F70();
        D_001F5730 = D_001F5730 + (0.25f * STEP);
    }
}
