/* RAC5 role
 * Symbol: func_016740
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_025720 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x016798
 */
extern void func_0241D0(char *o, int id);
extern void func_024658(char *o, char *buf, int id, int n);
extern int func_025720(int id, int v);
extern char *func_1439E8(int id);
extern char D_0027EA68[];
extern int sprintf();
extern void func_0C3E80(int a, char *b, int c, int d);

void func_016740(char *o, int id)
{
    char buf[0x40];

    func_0241D0(o, id);
    func_024658(o, buf, id, 0x40);
    if (func_025720(id, *(int *)(o + 0xF8))) {
        sprintf(D_0027EA68, func_1439E8(0x1669), buf);
    } else {
        sprintf(D_0027EA68, func_1439E8(0x1668), buf);
    }
    func_0C3E80(0, D_0027EA68, 0, 0x4B);
}
