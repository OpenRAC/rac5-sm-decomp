/* RAC5 role
 * Symbol: func_0B7728
 * Name: ShowSaveRetryPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Formats 0x1A85 into the shared message buffer and presents choices 0x1A44 and
 *   0x1649 at page level 10.
 * Evidence: Step 2 of UpdateSaveDialog uses this question. Accepting it calls func_0B77C8
 *   to restart the operation.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B8420
 */
extern char D_0026B0E8[];
extern void *func_10E8A8(int a0);
extern int sprintf(char *s, const char *fmt, ...);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a0);

void func_0B7728(void)
{
    char *s1;
    char *v;

    sprintf(D_0026B0E8, (char *)func_10E8A8(0x1A85));
    s1 = (char *)func_10E8A8(0x1A44);
    v = (char *)func_10E8A8(0x1649);
    func_0C5B88(3, D_0026B0E8, s1, v);
    func_0C5BC0(0xA);
}
