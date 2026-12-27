/* RAC5 role
 * Symbol: func_0B78A8
 * Name: ShowSaveFallbackPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Shows message 0x1A92 with options 0x173C and 0x1649 and requests page level
 *   10.
 * Evidence: UpdateSaveDialog opens this question when the player declines the numbered
 *   prompt in step 7. The next answer is handled in step 6.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B85A0
 */
extern int func_10F9D0(int a0);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a0);

void func_0B78A8(void)
{
    int s1;
    int s0;
    int v;

    s1 = func_10F9D0(0x1A92);
    s0 = func_10F9D0(0x173C);
    v = func_10F9D0(0x1649);
    func_0C5F20(3, (const char *)s1, (const char *)s0, (const char *)v);
    func_0C5F58(0xA);
}
