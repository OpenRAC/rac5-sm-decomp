/* RAC5 role
 * Symbol: func_0B7100
 * Name: ShowCardRetryPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Asks whether to continue after a card error with text 0x1923 and choices
 *   0x1A44 and 0x1649. Requests page level 8.
 * Evidence: UpdateSaveDialog uses this question in steps 5 and 10. The first choice
 *   retries a different operation in each step.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B7DF8
 */
extern int func_10DFE0(int id);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a0);

void func_0B7100(void)
{
    int r1;
    int r2;
    int r3;

    r1 = func_10DFE0(0x1923);
    r2 = func_10DFE0(0x1A44);
    r3 = func_10DFE0(0x1649);
    func_0C5620(3, (const char *)r1, (const char *)r2, (const char *)r3);
    func_0C5658(8);
}
