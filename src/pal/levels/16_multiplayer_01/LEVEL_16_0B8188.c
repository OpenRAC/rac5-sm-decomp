/* RAC5 role
 * Symbol: func_0B8188
 * Name: ShowMissingCardPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Offers 0x1A44 and 0x1649 under message 0x1A91 when the card check fails.
 *   Requests page level 8.
 * Evidence: UpdateSaveDialog displays it when func_10FC58 returns zero. Choosing the
 *   first option sends the dialog back to step 3.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B8E80
 */
int func_10F330(int key);
void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
void func_0C6680(int v);

void func_0B8188(void)
{
    int x;
    int y;
    int z;

    x = func_10F330(0x1A91);
    y = func_10F330(0x1A44);
    z = func_10F330(0x1649);
    func_0C6648(3, (const char *)x, (const char *)y, (const char *)z);
    func_0C6680(8);
}
