/* RAC5 role
 * Symbol: func_0B7668
 * Name: ShowCardRetryPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Asks whether to continue after a card error with text 0x1923 and choices
 *   0x1A44 and 0x1649. Requests page level 8.
 * Evidence: UpdateSaveDialog uses this question in steps 5 and 10. The first choice
 *   retries a different operation in each step.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B8360
 */
extern int func_10E8A8(int id);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a0);

void func_0B7668(void)
{
    int r1;
    int r2;
    int r3;

    r1 = func_10E8A8(0x1923);
    r2 = func_10E8A8(0x1A44);
    r3 = func_10E8A8(0x1649);
    func_0C5B88(3, (const char *)r1, (const char *)r2, (const char *)r3);
    func_0C5BC0(8);
}
