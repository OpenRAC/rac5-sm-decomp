/* RAC5 role
 * Symbol: func_015CC8
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_024D70 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x015D20
 */
extern void func_023820(char *o, int id);
extern void func_023CA8(char *o, char *buf, int id, int n);
extern int func_024D70(int id, int v);
extern char *func_130878(int id);
extern char D_0024A668[];
extern int sprintf();
extern void func_0B8D78(int a, char *b, int c, int d);

void func_015CC8(char *o, int id)
{
    char buf[0x40];

    func_023820(o, id);
    func_023CA8(o, buf, id, 0x40);
    if (func_024D70(id, *(int *)(o + 0xF8))) {
        sprintf(D_0024A668, func_130878(0x1669), buf);
    } else {
        sprintf(D_0024A668, func_130878(0x1668), buf);
    }
    func_0B8D78(0, D_0024A668, 0, 0x4B);
}
