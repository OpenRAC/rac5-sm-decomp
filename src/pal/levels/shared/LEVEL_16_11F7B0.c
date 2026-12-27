/* RAC5 role
 * Symbol: func_11F7B0
 * Name: DrawMultiplayerMenuHeading
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws the shared multiplayer menu with heading 0x1916 and the standard icon
 *   set.
 * Evidence: func_11E188 receives D_001B9238, the icons also used on the save screen, and
 *   draws display 0x20 before the menu.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x1209F0
 */
extern char *func_10F330(int key);
extern void func_11E188(void *text, int display_id, int *icon_ids);
extern int D_001B9238[4];

void func_11F7B0(void)
{
    func_11E188(func_10F330(0x1916), 0x20, D_001B9238);
}
