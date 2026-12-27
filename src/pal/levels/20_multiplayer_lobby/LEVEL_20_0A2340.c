/* RAC5 role
 * Symbol: func_0A2340
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_00111308 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_0E28E0 reports failure.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A2FC8
 */
extern unsigned char D_00111308;
extern int func_0E2860(int a0);
extern int func_0E2118(int a0);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a0);
extern int func_0E28E0(void);
extern int func_0E2980(void);
extern void func_0E2B58(void);
extern void func_0E2B80(int a0);
extern int func_0B1068(int key, int state, int arg);
extern void func_0E4B98(int *p, int a1);
extern void func_0E4BC8(char *record);

void func_0A2340(int *o)
{
    if (func_0E2860(1) != 0) {
        func_0B0B78(0, (const char *)(func_0E2118(0x1AB8)), 0, 0);
        func_0B0BB0(4);
    } else if (func_0E28E0() != 0) {
        if (D_00111308 != 0) {
            func_0E2980();
            func_0E2B58();
            func_0E4B98(o, 0x16);
        } else {
            func_0B1068(2, 0x1ABA, 0x164B);
            func_0E2980();
            func_0E2B58();
            func_0E2B80(1);
            func_0E4BC8((char *)o);
        }
    } else {
        func_0E4B98(o, 8);
    }
}
