/* RAC5 role
 * Symbol: func_016020
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_023E38 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x016078
 */
extern void func_022A50(char *o, int id);
extern void func_022ED8(char *o, char *buf, int id, int n);
extern int func_023E38(int id, int v);
extern char *func_12DE28(int id);
extern char D_0021B4E8[];
extern int sprintf();
extern void func_0B7538(int a, char *b, int c, int d);

void func_016020(char *o, int id)
{
    char buf[0x40];

    func_022A50(o, id);
    func_022ED8(o, buf, id, 0x40);
    if (func_023E38(id, *(int *)(o + 0xF8))) {
        sprintf(D_0021B4E8, func_12DE28(0x1669), buf);
    } else {
        sprintf(D_0021B4E8, func_12DE28(0x1668), buf);
    }
    func_0B7538(0, D_0021B4E8, 0, 0x4B);
}
