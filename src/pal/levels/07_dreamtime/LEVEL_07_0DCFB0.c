/* RAC5 role
 * Symbol: func_0DCFB0
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_00214ED0 and calling func_0C8C18 or resolves message 0x1A63 into
 *   D_0021AB1C once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_0021AB24
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_0021AB2C. While the fade value is nonzero func_01BE30 is called and the
 *   animation value D_0021AB30 advances by 0.25.
 * Evidence: func_1354B0 looks up a message string, func_135BF8 reports a
 *   blocked save (memory card busy), and func_0DD1A8 sets the timer
 *   D_0021AB20. The overlay drawing routine of the same module uses D_0021AB24
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0DDEC0
 */

/* LEVEL_07.REL:0x0DDEC0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_0021AB48;
extern unsigned char *D_00246CA8;
extern int D_0021AB1C;
extern unsigned char D_00214ED0;
extern int D_0021AB20;
extern int D_0021AB24;
extern unsigned char D_0021AB28;
extern unsigned char D_0021AB29;
extern int D_0021AB2C;
extern float D_0021AB30;

extern void func_027830(int index, unsigned char value, unsigned char bit);
extern int func_135EC0(int unused);
extern int func_135D58(void);
extern int func_1367E8(void);
extern void func_135D70(void);
extern int func_028638(void);
extern int func_01AF28(int a);
extern unsigned int func_0D9980(void);
extern int func_0BDD90(void);
extern void func_0C8C18(void);
extern char *func_1354B0(int key);
extern long long func_0D9D08(int value);
extern int func_135BF8(int unused);
extern int func_135DE0(int unused);
extern void func_0DCF18(void);
extern int func_0DD1A8(unsigned char value);
extern void func_01BE30(void);

static __inline__ void RequestSaveScreen(void)
{
    D_00214ED0 = 1;
    func_0C8C18();
}

void func_0DCFB0(void)
{
    if (D_0021AB48 != 0) {
        D_0021AB48 = D_0021AB48 - 1;
        return;
    }
    if (D_00246CA8[0x15148] == 0) {
        func_027830(0x91, 1, 0);
    }
    if (func_135EC0(0) != 0 && ((int (*)(int unused))func_135D58)(0) != 0 && func_1367E8() == 0) {
        func_135D70();
        if (func_028638() == 0) {
            if (func_01AF28(6) == 0) {
                RequestSaveScreen();
            } else if (func_0D9980() == 0 && func_0BDD90() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_0021AB1C == 0) {
        D_0021AB1C = (int)func_1354B0(0x1A63);
    }
    if (func_0D9D08(D_0021AB1C) != 0 || (func_135BF8(0) != 0 && func_135DE0(0) != 0)) {
        func_0DCF18();
        func_0DD1A8(2);
    }
    if (D_0021AB20 != 0) {
        D_0021AB20 = D_0021AB20 - 1;
    }
    D_0021AB24 = D_0021AB20 == 0 ? D_0021AB24 - D_0021AB28 : D_0021AB24 + D_0021AB29;
    if (D_0021AB24 > D_0021AB2C) {
        D_0021AB24 = D_0021AB2C;
    }
    if (D_0021AB24 < 0) {
        D_0021AB24 = 0;
    }
    if (D_0021AB24 != 0) {
        func_01BE30();
        D_0021AB30 = D_0021AB30 + (0.25f * STEP);
    }
}
