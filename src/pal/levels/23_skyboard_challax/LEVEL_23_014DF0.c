/* RAC5 role
 * Symbol: func_014DF0
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_022F40 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x014E48
 */
extern void func_021C60(char *o, int id);
extern void func_0220E8(char *o, char *buf, int id, int n);
extern int func_022F40(int id, int v);
extern char *func_123C28(int id);
extern char D_001FCC68[];
extern int sprintf();
extern void func_0AFD28(int a, char *b, int c, int d);

void func_014DF0(char *o, int id)
{
    char buf[0x40];

    func_021C60(o, id);
    func_0220E8(o, buf, id, 0x40);
    if (func_022F40(id, *(int *)(o + 0xF8))) {
        sprintf(D_001FCC68, func_123C28(0x1669), buf);
    } else {
        sprintf(D_001FCC68, func_123C28(0x1668), buf);
    }
    func_0AFD28(0, D_001FCC68, 0, 0x4B);
}
