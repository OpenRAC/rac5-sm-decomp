/* RAC5 role
 * Symbol: func_0B7F70
 * Name: ShowSaveFailurePrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Offers two choices after the card operation fails, using message 0x1A93 and
 *   options 0x173C and 0x1649.
 * Evidence: UpdateSaveDialog calls this in step 9 on a nonzero func_10FB28 result and
 *   switches to step 6. RequestPageLevel receives 10.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B8C68
 */
int func_10F330(int id);
void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
void func_0C6680(int a);

void func_0B7F70(void)
{
    int h1;
    int h2;
    int h3;

    h1 = func_10F330(0x1A93);
    h2 = func_10F330(0x173C);
    h3 = func_10F330(0x1649);
    func_0C6648(3, (const char *)h1, (const char *)h2, (const char *)h3);
    func_0C6680(10);
}
