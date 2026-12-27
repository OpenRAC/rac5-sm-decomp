/* RAC5 role
 * Symbol: func_015EA0
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_024198 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x015EF8
 */
extern void func_022C48(char *o, int id);
extern void func_0230D0(char *o, char *buf, int id, int n);
extern int func_024198(int id, int v);
extern char *func_12B448(int id);
extern char D_00216F68[];
extern int sprintf();
extern void func_0B6240(int a, char *b, int c, int d);

void func_015EA0(char *o, int id)
{
    char buf[0x40];

    func_022C48(o, id);
    func_0230D0(o, buf, id, 0x40);
    if (func_024198(id, *(int *)(o + 0xF8))) {
        sprintf(D_00216F68, func_12B448(0x1669), buf);
    } else {
        sprintf(D_00216F68, func_12B448(0x1668), buf);
    }
    func_0B6240(0, D_00216F68, 0, 0x4B);
}
