/* RAC5 role
 * Symbol: func_0A2560
 * Name: ShowCardSpacePrompt
 * Kind: inferred
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Inserts the card value into 0x1922 and offers 0x173C and 0x1649 at page level
 *   8. Uses a fallback if the value is missing or the card check fails.
 * Evidence: Step 7 of UpdateSaveDialog uses this prompt. func_0E3248 returns -1 for a
 *   missing record. The units of the space estimate are unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A31E8
 */
int func_0E3248(void);
int func_0E3270(void);
int func_0E2A40(int a);
char *func_0E2118(int a);
int sprintf(char *buf, const char *fmt, ...);
void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
void func_0B0BB0(int a);
extern char D_0019D628[];

void func_0A2560(void)
{
    unsigned int s1;
    unsigned int t;
    char *s0;

    s1 = func_0E3248();
    if (s1 == 0xFFFFFFFFu) {
        t = func_0E3270();
    } else {
        t = s1;
    }
    s1 = t;
    if (func_0E2A40(0) == 0) {
        s1 = func_0E3270();
    }
    s0 = D_0019D628;
    sprintf(s0, func_0E2118(0x1922), s1);
    s1 = (int)func_0E2118(0x173C);
    func_0B0B78(3, s0, (const char *)s1, func_0E2118(0x1649));
    ((int (*)(int a))func_0B0BB0)(8);
}
