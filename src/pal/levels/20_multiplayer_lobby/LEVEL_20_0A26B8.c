/* RAC5 role
 * Symbol: func_0A26B8
 * Name: ShowMissingCardPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Offers 0x1A44 and 0x1649 under message 0x1A91 when the card check fails.
 *   Requests page level 8.
 * Evidence: UpdateSaveDialog displays it when func_0E2A40 returns zero. Choosing the
 *   first option sends the dialog back to step 3.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A3340
 */
int func_0E2118(int key);
void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
void func_0B0BB0(int v);

void func_0A26B8(void)
{
    int x;
    int y;
    int z;

    x = func_0E2118(0x1A91);
    y = func_0E2118(0x1A44);
    z = func_0E2118(0x1649);
    func_0B0B78(3, (const char *)x, (const char *)y, (const char *)z);
    func_0B0BB0(8);
}
