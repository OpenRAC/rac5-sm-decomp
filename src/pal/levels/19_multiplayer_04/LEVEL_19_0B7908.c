/* RAC5 role
 * Symbol: func_0B7908
 * Name: ShowCardSpacePrompt
 * Kind: inferred
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Inserts the card value into 0x1922 and offers 0x173C and 0x1649 at page level
 *   8. Uses a fallback if the value is missing or the card check fails.
 * Evidence: Step 7 of UpdateSaveDialog uses this prompt. func_110B00 returns -1 for a
 *   missing record. The units of the space estimate are unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B8600
 */
int func_110B00(void);
int func_110B28(void);
int func_1102F8(int a);
char *func_10F9D0(int a);
int sprintf(char *buf, const char *fmt, ...);
void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
void func_0C5F58(int a);
extern char D_00279F68[];

void func_0B7908(void)
{
    unsigned int s1;
    unsigned int t;
    char *s0;

    s1 = func_110B00();
    if (s1 == 0xFFFFFFFFu) {
        t = func_110B28();
    } else {
        t = s1;
    }
    s1 = t;
    if (func_1102F8(0) == 0) {
        s1 = func_110B28();
    }
    s0 = D_00279F68;
    sprintf(s0, func_10F9D0(0x1922), s1);
    s1 = (int)func_10F9D0(0x173C);
    func_0C5F20(3, s0, (const char *)s1, func_10F9D0(0x1649));
    ((int (*)(int a))func_0C5F58)(8);
}
