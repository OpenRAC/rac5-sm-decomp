/* RAC5 role
 * Symbol: func_015328
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_0235A8 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x015380
 */
extern void func_022058(char *o, int id);
extern void func_0224E0(char *o, char *buf, int id, int n);
extern int func_0235A8(int id, int v);
extern char *func_128B80(int id);
extern char D_0021C568[];
extern int sprintf();
extern void func_0B3890(int a, char *b, int c, int d);

void func_015328(char *o, int id)
{
    char buf[0x40];

    func_022058(o, id);
    func_0224E0(o, buf, id, 0x40);
    if (func_0235A8(id, *(int *)(o + 0xF8))) {
        sprintf(D_0021C568, func_128B80(0x1669), buf);
    } else {
        sprintf(D_0021C568, func_128B80(0x1668), buf);
    }
    func_0B3890(0, D_0021C568, 0, 0x4B);
}
