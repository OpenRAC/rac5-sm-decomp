/* RAC5 role
 * Symbol: func_0168A8
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_025800 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x016900
 */
extern void func_024418(char *o, int id);
extern void func_0248A0(char *o, char *buf, int id, int n);
extern int func_025800(int id, int v);
extern char *func_138860(int id);
extern char D_00246CE8[];
extern int sprintf();
extern void func_0BF8A0(int a, char *b, int c, int d);

void func_0168A8(char *o, int id)
{
    char buf[0x40];

    func_024418(o, id);
    func_0248A0(o, buf, id, 0x40);
    if (func_025800(id, *(int *)(o + 0xF8))) {
        sprintf(D_00246CE8, func_138860(0x1669), buf);
    } else {
        sprintf(D_00246CE8, func_138860(0x1668), buf);
    }
    func_0BF8A0(0, D_00246CE8, 0, 0x4B);
}
