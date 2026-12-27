/* RAC5 role
 * Symbol: func_0A2718
 * Name: ShowSaveRetryPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Formats 0x1A85 into the shared message buffer and presents choices 0x1A44 and
 *   0x1649 at page level 10.
 * Evidence: Step 2 of UpdateSaveDialog uses this question. Accepting it calls func_0A27B8
 *   to restart the operation.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A33A0
 */
extern char D_0019D628[];
extern void *func_0E2118(int a0);
extern int sprintf(char *s, const char *fmt, ...);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a0);

void func_0A2718(void)
{
    char *s1;
    char *v;

    sprintf(D_0019D628, (char *)func_0E2118(0x1A85));
    s1 = (char *)func_0E2118(0x1A44);
    v = (char *)func_0E2118(0x1649);
    func_0B0B78(3, D_0019D628, s1, v);
    func_0B0BB0(0xA);
}
