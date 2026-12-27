/* RAC5 role
 * Symbol: func_0B7160
 * Name: ShowMissingCardPrompt
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Offers 0x1A44 and 0x1649 under message 0x1A91 when the card check fails.
 *   Requests page level 8.
 * Evidence: UpdateSaveDialog displays it when func_10E908 returns zero. Choosing the
 *   first option sends the dialog back to step 3.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B7E58
 */
int func_10DFE0(int key);
void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
void func_0C5658(int v);

void func_0B7160(void)
{
    int x;
    int y;
    int z;

    x = func_10DFE0(0x1A91);
    y = func_10DFE0(0x1A44);
    z = func_10DFE0(0x1649);
    func_0C5620(3, (const char *)x, (const char *)y, (const char *)z);
    func_0C5658(8);
}
