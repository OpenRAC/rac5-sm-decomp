/* RAC5 role
 * Symbol: func_11F938
 * Name: DrawAlternateMenuHeading
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws the multiplayer menu with heading 0x1918 and the alternate icons.
 * Evidence: func_11E188 draws the same display 0x20 as func_11F7B0, but the icons come
 *   from D_001B9248.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x120B78
 */
extern char *func_10F330(int key);
extern void func_11E188(void *text, int display_id, int *icon_ids);
extern int D_001B9248[4];

void func_11F938(void)
{
    func_11E188(func_10F330(0x1918), 0x20, D_001B9248);
}
