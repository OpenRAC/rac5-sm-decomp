/* RAC5 role
 * Symbol: func_0B7A60
 * Name: ShowMissingCardPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Offers 0x1A44 and 0x1649 under message 0x1A91 when the card check fails.
 *   Requests page level 8.
 * Evidence: UpdateSaveDialog displays it when func_1102F8 returns zero. Choosing the
 *   first option sends the dialog back to step 3.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B8758
 */
int func_10F9D0(int key);
void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
void func_0C5F58(int v);

void func_0B7A60(void)
{
    int x;
    int y;
    int z;

    x = func_10F9D0(0x1A91);
    y = func_10F9D0(0x1A44);
    z = func_10F9D0(0x1649);
    func_0C5F20(3, (const char *)x, (const char *)y, (const char *)z);
    func_0C5F58(8);
}
