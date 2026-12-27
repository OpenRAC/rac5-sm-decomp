/* RAC5 role
 * Symbol: func_0B7570
 * Name: ShowCardSpacePrompt
 * Kind: inferred
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Inserts the card value into 0x1922 and offers 0x173C and 0x1649 at page level
 *   8. Uses a fallback if the value is missing or the card check fails.
 * Evidence: Step 7 of UpdateSaveDialog uses this prompt. func_10F9D8 returns -1 for a
 *   missing record. The units of the space estimate are unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B8268
 */
int func_10F9D8(void);
int func_10FA00(void);
int func_10F1D0(int a);
char *func_10E8A8(int a);
int sprintf(char *buf, const char *fmt, ...);
void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
void func_0C5BC0(int a);
extern char D_0026B0E8[];

void func_0B7570(void)
{
    unsigned int s1;
    unsigned int t;
    char *s0;

    s1 = func_10F9D8();
    if (s1 == 0xFFFFFFFFu) {
        t = func_10FA00();
    } else {
        t = s1;
    }
    s1 = t;
    if (func_10F1D0(0) == 0) {
        s1 = func_10FA00();
    }
    s0 = D_0026B0E8;
    sprintf(s0, func_10E8A8(0x1922), s1);
    s1 = (int)func_10E8A8(0x173C);
    func_0C5B88(3, s0, (const char *)s1, func_10E8A8(0x1649));
    ((int (*)(int a))func_0C5BC0)(8);
}
