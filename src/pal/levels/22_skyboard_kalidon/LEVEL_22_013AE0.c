/* RAC5 role
 * Symbol: func_013AE0
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_01FCD8 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x013B38
 */
extern void func_01E9F8(char *o, int id);
extern void func_01EE80(char *o, char *buf, int id, int n);
extern int func_01FCD8(int id, int v);
extern char *func_109980(int id);
extern char D_001813E8[];
extern int sprintf();
extern void func_0A7438(int a, char *b, int c, int d);

void func_013AE0(char *o, int id)
{
    char buf[0x40];

    func_01E9F8(o, id);
    func_01EE80(o, buf, id, 0x40);
    if (func_01FCD8(id, *(int *)(o + 0xF8))) {
        sprintf(D_001813E8, func_109980(0x1669), buf);
    } else {
        sprintf(D_001813E8, func_109980(0x1668), buf);
    }
    func_0A7438(0, D_001813E8, 0, 0x4B);
}
