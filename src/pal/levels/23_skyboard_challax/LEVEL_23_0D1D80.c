/* RAC5 role
 * Symbol: func_0D1D80
 * Name: UpdateSavePrompt
 * Kind: inferred
 * Subsystem: Menu / Save prompt
 * Confidence: medium
 * Behavior: Runs once per frame after a start delay counter has expired. It
 *   polls the save state, either requests a screen change by setting
 *   D_001D3FD0 and calling func_0BD958 or resolves message 0x1A63 into
 *   D_001D9C1C once, and arms the prompt timer when that message is current or
 *   saving is blocked. The timer is decremented, and the fade value D_001D9C24
 *   moves up while the timer runs and down afterwards, clamped to 0 and
 *   D_001D9C2C. While the fade value is nonzero func_01A280 is called and the
 *   animation value D_001D9C30 advances by 0.25.
 * Evidence: func_123C28 looks up a message string, func_124370 reports a
 *   blocked save (memory card busy), and func_0D1F78 sets the timer
 *   D_001D9C20. The overlay drawing routine of the same module uses D_001D9C24
 *   as its alpha byte. The meaning of the 0x91 progress flag and of the screen
 *   codes 6 and 0x22 is not established.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0D2C20
 */

/* LEVEL_23.REL:0x0D2C20 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_001D9C48;
extern unsigned char *D_001FE828;
extern int D_001D9C1C;
extern unsigned char D_001D3FD0;
extern int D_001D9C20;
extern int D_001D9C24;
extern unsigned char D_001D9C28;
extern unsigned char D_001D9C29;
extern int D_001D9C2C;
extern float D_001D9C30;

extern void func_025228(int index, unsigned char value, unsigned char bit);
extern int func_124638(int unused);
extern int func_1244D0(void);
extern int func_124F60(void);
extern void func_1244E8(void);
extern int func_026008(void);
extern int func_019378(int a);
extern unsigned int func_0CE750(void);
extern int func_0B2AC8(void);
extern void func_0BD958(void);
extern char *func_123C28(int key);
extern long long func_0CEAD8(int value);
extern int func_124370(int unused);
extern int func_124558(int unused);
extern void func_0D1CE8(void);
extern int func_0D1F78(unsigned char value);
extern void func_01A280(void);

static __inline__ void RequestSaveScreen(void)
{
    D_001D3FD0 = 1;
    func_0BD958();
}

void func_0D1D80(void)
{
    if (D_001D9C48 != 0) {
        D_001D9C48 = D_001D9C48 - 1;
        return;
    }
    if (D_001FE828[0x15148] == 0) {
        func_025228(0x91, 1, 0);
    }
    if (func_124638(0) != 0 && ((int (*)(int unused))func_1244D0)(0) != 0 && func_124F60() == 0) {
        func_1244E8();
        if (func_026008() == 0) {
            if (func_019378(6) == 0) {
                RequestSaveScreen();
            } else if (func_0CE750() == 0 && func_0B2AC8() != 0x22) {
                RequestSaveScreen();
            }
        }
    } else if (D_001D9C1C == 0) {
        D_001D9C1C = (int)func_123C28(0x1A63);
    }
    if (func_0CEAD8(D_001D9C1C) != 0 || (func_124370(0) != 0 && func_124558(0) != 0)) {
        func_0D1CE8();
        func_0D1F78(2);
    }
    if (D_001D9C20 != 0) {
        D_001D9C20 = D_001D9C20 - 1;
    }
    D_001D9C24 = D_001D9C20 == 0 ? D_001D9C24 - D_001D9C28 : D_001D9C24 + D_001D9C29;
    if (D_001D9C24 > D_001D9C2C) {
        D_001D9C24 = D_001D9C2C;
    }
    if (D_001D9C24 < 0) {
        D_001D9C24 = 0;
    }
    if (D_001D9C24 != 0) {
        func_01A280();
        D_001D9C30 = D_001D9C30 + (0.25f * STEP);
    }
}
