/* RAC5 role
 * Symbol: func_0138C8
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_01F208 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0138F0
 */
extern void func_01DF40(char *o, int id);
extern void func_01E3C8(char *o, char *buf, int id, int n);
extern int func_01F208(int id, int v);
extern char *func_0F1378(int id);
extern char D_00177968[];
extern int sprintf();
extern void func_099600(int a, char *b, int c, int d);

void func_0138C8(char *o, int id)
{
    char buf[0x40];

    func_01DF40(o, id);
    func_01E3C8(o, buf, id, 0x40);
    if (func_01F208(id, *(int *)(o + 0xF8))) {
        sprintf(D_00177968, func_0F1378(0x1669), buf);
    } else {
        sprintf(D_00177968, func_0F1378(0x1668), buf);
    }
    func_099600(0, D_00177968, 0, 0x4B);
}
