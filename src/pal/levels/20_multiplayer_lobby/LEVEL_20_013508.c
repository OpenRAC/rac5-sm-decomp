/* RAC5 role
 * Symbol: func_013508
 * Name: ShowEquipmentMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: high
 * Behavior: Refreshes equipment flags and formats the item name with text 5737 or 5736.
 *   Sends the result to the player's display for 75 frames.
 * Evidence: UpdateItemUpgradeScreen calls this routine. func_01F568 selects the template
 *   and the player number minus one selects the display.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x013530
 */
extern void func_01E288(char *record, int wanted);
extern void func_01E6B0(void *object, void *value, int mode, int extra);
extern int func_01F568(int mode, int field);
extern char *func_0E2118(int id);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_092500(int a0, char *a1, int a2, int a3);
extern char D_00135E68[];

void func_013508(char *o, int mode)
{
    char buf[64];
    int v;

    func_01E288(o, mode);
    func_01E6B0(o, buf, mode, 0x40);
    v = func_01F568(mode, *(int *)(o + 0xF8));
    if (v != 0) {
        sprintf(D_00135E68, func_0E2118(0x1669), buf);
    } else {
        sprintf(D_00135E68, func_0E2118(0x1668), buf);
    }
    func_092500(*(int *)(o + 0xF4) - 1, D_00135E68, 0, 0x4B);
}
