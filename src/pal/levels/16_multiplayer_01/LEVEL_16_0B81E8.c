/* RAC5 role
 * Symbol: func_0B81E8
 * Name: ShowSaveRetryPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Formats 0x1A85 into the shared message buffer and presents choices 0x1A44 and
 *   0x1649 at page level 10.
 * Evidence: Step 2 of UpdateSaveDialog uses this question. Accepting it calls func_0B8288
 *   to restart the operation.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B8EE0
 */
extern char D_00279DE8[];
extern void *func_10F330(int a0);
extern int sprintf(char *s, const char *fmt, ...);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a0);

void func_0B81E8(void)
{
    char *s1;
    char *v;

    sprintf(D_00279DE8, (char *)func_10F330(0x1A85));
    s1 = (char *)func_10F330(0x1A44);
    v = (char *)func_10F330(0x1649);
    func_0C6648(3, D_00279DE8, s1, v);
    func_0C6680(0xA);
}
