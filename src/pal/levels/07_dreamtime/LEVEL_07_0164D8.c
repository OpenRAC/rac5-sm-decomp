/* RAC5 role
 * Symbol: func_0164D8
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_025468 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x016530
 */
extern void func_023F18(char *o, int id);
extern void func_0243A0(char *o, char *buf, int id, int n);
extern int func_025468(int id, int v);
extern char *func_1354B0(int id);
extern char D_002450E8[];
extern int sprintf();
extern void func_0BAFF0(int a, char *b, int c, int d);

void func_0164D8(char *o, int id)
{
    char buf[0x40];

    func_023F18(o, id);
    func_0243A0(o, buf, id, 0x40);
    if (func_025468(id, *(int *)(o + 0xF8))) {
        sprintf(D_002450E8, func_1354B0(0x1669), buf);
    } else {
        sprintf(D_002450E8, func_1354B0(0x1668), buf);
    }
    func_0BAFF0(0, D_002450E8, 0, 0x4B);
}
