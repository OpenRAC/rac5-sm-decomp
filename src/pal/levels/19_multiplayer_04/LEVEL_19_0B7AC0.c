/* RAC5 role
 * Symbol: func_0B7AC0
 * Name: ShowSaveRetryPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Formats 0x1A85 into the shared message buffer and presents choices 0x1A44 and
 *   0x1649 at page level 10.
 * Evidence: Step 2 of UpdateSaveDialog uses this question. Accepting it calls func_0B7B60
 *   to restart the operation.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B87B8
 */
extern char D_00279F68[];
extern void *func_10F9D0(int a0);
extern int sprintf(char *s, const char *fmt, ...);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a0);

void func_0B7AC0(void)
{
    char *s1;
    char *v;

    sprintf(D_00279F68, (char *)func_10F9D0(0x1A85));
    s1 = (char *)func_10F9D0(0x1A44);
    v = (char *)func_10F9D0(0x1649);
    func_0C5F20(3, D_00279F68, s1, v);
    func_0C5F58(0xA);
}
