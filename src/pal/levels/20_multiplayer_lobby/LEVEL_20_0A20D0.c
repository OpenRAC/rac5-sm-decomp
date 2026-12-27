/* RAC5 role
 * Symbol: func_0A20D0
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_00111308 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A2D58
 */
extern unsigned char D_00111308;

extern int func_0E2860(int arg);
extern int func_0E2118(int id);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a);
extern int func_0E28E0(void);
extern int func_0E2980(void);
extern void func_0E2B58(void);
extern void func_0E4B98(int *p, int a1);
extern int func_0B1068(int key, int state, int arg);
extern void func_0E2B80(int value);
extern void func_0E4BC8(char *record);

void func_0A20D0(int *o)
{
    if (func_0E2860(1) != 0) {
        func_0B0B78(0, (const char *)(func_0E2118(0x1A9C)), 0, 0);
        func_0B0BB0(4);
    } else if (func_0E28E0() != 0) {
        if (D_00111308 != 0) {
            func_0E2980();
            func_0E2B58();
            func_0E4B98(o, 0x15);
        } else {
            func_0B1068(2, 0x1A9D, 0x164B);
            func_0E2980();
            func_0E2B58();
            func_0E2B80(1);
            func_0E4BC8((char *)o);
        }
    } else {
        func_0E2B80(1);
        func_0E4B98(o, 0x1D);
    }
}
