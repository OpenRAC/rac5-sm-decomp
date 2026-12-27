/* RAC5 role
 * Symbol: func_014D78
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_022C78 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x014DD0
 */
extern void func_021830(char *o, int id);
extern void func_021CB8(char *o, char *buf, int id, int n);
extern int func_022C78(int id, int v);
extern char *func_127FB0(int id);
extern char D_001FB6E8[];
extern int sprintf();
extern void func_0B2820(int a, char *b, int c, int d);

void func_014D78(char *o, int id)
{
    char buf[0x40];

    func_021830(o, id);
    func_021CB8(o, buf, id, 0x40);
    if (func_022C78(id, *(int *)(o + 0xF8))) {
        sprintf(D_001FB6E8, func_127FB0(0x1669), buf);
    } else {
        sprintf(D_001FB6E8, func_127FB0(0x1668), buf);
    }
    func_0B2820(0, D_001FB6E8, 0, 0x4B);
}
