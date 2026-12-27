/* RAC5 role
 * Symbol: func_015CE0
 * Name: ShowItemAcquisition
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Refresh the held item, format its name into the acquisition message and post
 *   it with a duration of 75 ticks.
 * Evidence: UpdateItemUpgradeScreen passes the player and item ID. func_024EA0 selects
 *   0x1669 or 0x1668. Both English templates announce the named item.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x015D38
 */
extern void func_023AB8(char *o, int id);
extern void func_023F40(char *o, char *buf, int id, int n);
extern int func_024EA0(int id, int v);
extern char *func_1324B0(int id);
extern char D_0022F7E8[];
extern int sprintf();
extern void func_0B8F90(int a, char *b, int c, int d);

void func_015CE0(char *o, int id)
{
    char buf[0x40];

    func_023AB8(o, id);
    func_023F40(o, buf, id, 0x40);
    if (func_024EA0(id, *(int *)(o + 0xF8))) {
        sprintf(D_0022F7E8, func_1324B0(0x1669), buf);
    } else {
        sprintf(D_0022F7E8, func_1324B0(0x1668), buf);
    }
    func_0B8F90(0, D_0022F7E8, 0, 0x4B);
}
