/* RAC5 role
 * Symbol: func_0E18E0
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_00215B90 and calling func_0CD4C8 or resolves message 0x1A63 into
 *   D_0021B7DC once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_0021B7E4
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_0021B7EC. While the fade value is nonzero func_01C0D0 is called and the
 *   animation value D_0021B7F0 advances by 0.25.
 * Evidence: func_138860 looks up a message string, func_138FA8 reports a
 *   blocked save (memory card busy), and func_0E1AD8 sets the timer
 *   D_0021B7E0. The overlay drawing routine of the same module uses D_0021B7E4
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0E27F0
 */

/* LEVEL_02.REL:0x0E27F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_0021B808;
extern unsigned char *D_002488A8;
extern int D_0021B7DC;
extern unsigned char D_00215B90;
extern int D_0021B7E0;
extern int D_0021B7E4;
extern unsigned char D_0021B7E8;
extern unsigned char D_0021B7E9;
extern int D_0021B7EC;
extern float D_0021B7F0;

extern void func_027CB8(int index, unsigned char value, unsigned char bit);
extern int func_139270(int unused);
extern int func_139108(void);
extern int func_139B98(void);
extern void func_139120(void);
extern int func_028AC0(void);
extern int func_01B1C8(int a);
extern unsigned int func_0DE2B0(void);
extern int func_0C2640(void);
extern void func_0CD4C8(void);
extern char *func_138860(int key);
extern long long func_0DE638(int value);
extern int func_138FA8(int unused);
extern int func_139190(int unused);
extern void func_0E1848(void);
extern int func_0E1AD8(unsigned char value);
extern void func_01C0D0(void);

static __inline__ void RequestSaveScreen(void)
{
    D_00215B90 = 1;
    func_0CD4C8();
}

void func_0E18E0(void)
{
    if (D_0021B808 != 0) {
        D_0021B808 = D_0021B808 - 1;
        return;
    }
    if (D_002488A8[0x15148] == 0) {
        func_027CB8(0x91, 1, 0);
    }
    if (func_139270(0) != 0 && ((int (*)(int unused))func_139108)(0) != 0 && func_139B98() == 0) {
        func_139120();
        if (func_028AC0() == 0) {
            if (func_01B1C8(6) == 0) {
                RequestSaveScreen();
            } else if (func_0DE2B0() == 0 && func_0C2640() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_0021B7DC == 0) {
        D_0021B7DC = (int)func_138860(0x1A63);
    }
    if (func_0DE638(D_0021B7DC) != 0 || (func_138FA8(0) != 0 && func_139190(0) != 0)) {
        func_0E1848();
        func_0E1AD8(2);
    }
    if (D_0021B7E0 != 0) {
        D_0021B7E0 = D_0021B7E0 - 1;
    }
    D_0021B7E4 = D_0021B7E0 == 0 ? D_0021B7E4 - D_0021B7E8 : D_0021B7E4 + D_0021B7E9;
    if (D_0021B7E4 > D_0021B7EC) {
        D_0021B7E4 = D_0021B7EC;
    }
    if (D_0021B7E4 < 0) {
        D_0021B7E4 = 0;
    }
    if (D_0021B7E4 != 0) {
        func_01C0D0();
        D_0021B7F0 = D_0021B7F0 + (0.25f * STEP);
    }
}
