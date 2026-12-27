/* RAC5 role
 * Symbol: func_0A2658
 * Name: ShowCardRetryPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Asks whether to continue after a card error with text 0x1923 and choices
 *   0x1A44 and 0x1649. Requests page level 8.
 * Evidence: UpdateSaveDialog uses this question in steps 5 and 10. The first choice
 *   retries a different operation in each step.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A32E0
 */
extern int func_0E2118(int id);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a0);

void func_0A2658(void)
{
    int r1;
    int r2;
    int r3;

    r1 = func_0E2118(0x1923);
    r2 = func_0E2118(0x1A44);
    r3 = func_0E2118(0x1649);
    func_0B0B78(3, (const char *)r1, (const char *)r2, (const char *)r3);
    func_0B0BB0(8);
}
