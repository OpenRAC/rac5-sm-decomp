/* RAC5 role
 * Symbol: func_015270
 * Name: ShowEquipmentMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: high
 * Behavior: Refreshes equipment flags and formats the item name with text 5737 or 5736.
 *   Sends the result to the player's display for 75 frames.
 * Evidence: UpdateItemUpgradeScreen calls this routine. func_0224A8 selects the template
 *   and the player number minus one selects the display.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x015298
 */
extern void func_0210A8(char *record, int wanted);
extern void func_0214D0(void *object, void *value, int mode, int extra);
extern int func_0224A8(int mode, int field);
extern char *func_10F9D0(int id);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0A78A8(int a0, char *a1, int a2, int a3);
extern char D_001DE668[];

void func_015270(char *o, int mode)
{
    char buf[64];
    int v;

    func_0210A8(o, mode);
    func_0214D0(o, buf, mode, 0x40);
    v = func_0224A8(mode, *(int *)(o + 0xF8));
    if (v != 0) {
        sprintf(D_001DE668, func_10F9D0(0x1669), buf);
    } else {
        sprintf(D_001DE668, func_10F9D0(0x1668), buf);
    }
    func_0A78A8(*(int *)(o + 0xF4) - 1, D_001DE668, 0, 0x4B);
}
