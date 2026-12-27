/* RAC5 role
 * Symbol: func_0B7FD0
 * Name: ShowSaveFallbackPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Shows message 0x1A92 with options 0x173C and 0x1649 and requests page level
 *   10.
 * Evidence: UpdateSaveDialog opens this question when the player declines the numbered
 *   prompt in step 7. The next answer is handled in step 6.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B8CC8
 */
extern int func_10F330(int a0);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a0);

void func_0B7FD0(void)
{
    int s1;
    int s0;
    int v;

    s1 = func_10F330(0x1A92);
    s0 = func_10F330(0x173C);
    v = func_10F330(0x1649);
    func_0C6648(3, (const char *)s1, (const char *)s0, (const char *)v);
    func_0C6680(0xA);
}
