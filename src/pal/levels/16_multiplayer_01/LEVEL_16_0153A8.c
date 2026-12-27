/* RAC5 role
 * Symbol: func_0153A8
 * Name: ShowEquipmentMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: high
 * Behavior: Refreshes equipment flags and formats the item name with text 5737 or 5736.
 *   Sends the result to the player's display for 75 frames.
 * Evidence: UpdateItemUpgradeScreen calls this routine. func_022868 selects the template
 *   and the player number minus one selects the display.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0153D0
 */
extern void func_021468(char *record, int wanted);
extern void func_021890(void *object, void *value, int mode, int extra);
extern int func_022868(int mode, int field);
extern char *func_10F330(int id);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0A7FD0(int a0, char *a1, int a2, int a3);
extern char D_001DE4E8[];

void func_0153A8(char *o, int mode)
{
    char buf[64];
    int v;

    func_021468(o, mode);
    func_021890(o, buf, mode, 0x40);
    v = func_022868(mode, *(int *)(o + 0xF8));
    if (v != 0) {
        sprintf(D_001DE4E8, func_10F330(0x1669), buf);
    } else {
        sprintf(D_001DE4E8, func_10F330(0x1668), buf);
    }
    func_0A7FD0(*(int *)(o + 0xF4) - 1, D_001DE4E8, 0, 0x4B);
}
