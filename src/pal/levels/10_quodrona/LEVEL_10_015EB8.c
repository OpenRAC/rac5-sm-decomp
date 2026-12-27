/* RAC5 role
 * Symbol: func_015EB8
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_024808 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x015F10
 */
extern void func_0232B8(char *o, int id);
extern void func_023740(char *o, char *buf, int id, int n);
extern int func_024808(int id, int v);
extern char *func_130310(int id);
extern char D_00238BE8[];
extern int sprintf();
extern void func_0BA2D8(int a, char *b, int c, int d);

void func_015EB8(char *o, int id)
{
    char buf[0x40];

    func_0232B8(o, id);
    func_023740(o, buf, id, 0x40);
    if (func_024808(id, *(int *)(o + 0xF8))) {
        sprintf(D_00238BE8, func_130310(0x1669), buf);
    } else {
        sprintf(D_00238BE8, func_130310(0x1668), buf);
    }
    func_0BA2D8(0, D_00238BE8, 0, 0x4B);
}
