/* RAC5 role
 * Symbol: func_0B7008
 * Name: ShowCardSpacePrompt
 * Kind: inferred
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Inserts the card value into 0x1922 and offers 0x173C and 0x1649 at page level
 *   8. Uses a fallback if the value is missing or the card check fails.
 * Evidence: Step 7 of UpdateSaveDialog uses this prompt. func_10F110 returns -1 for a
 *   missing record. The units of the space estimate are unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B7D00
 */
int func_10F110(void);
int func_10F138(void);
int func_10E908(int a);
char *func_10DFE0(int a);
int sprintf(char *buf, const char *fmt, ...);
void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
void func_0C5658(int a);
extern char D_0027A168[];

void func_0B7008(void)
{
    unsigned int s1;
    unsigned int t;
    char *s0;

    s1 = func_10F110();
    if (s1 == 0xFFFFFFFFu) {
        t = func_10F138();
    } else {
        t = s1;
    }
    s1 = t;
    if (func_10E908(0) == 0) {
        s1 = func_10F138();
    }
    s0 = D_0027A168;
    sprintf(s0, func_10DFE0(0x1922), s1);
    s1 = (int)func_10DFE0(0x173C);
    func_0C5620(3, s0, (const char *)s1, func_10DFE0(0x1649));
    ((int (*)(int a))func_0C5658)(8);
}
