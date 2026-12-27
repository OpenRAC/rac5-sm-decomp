/* RAC5 role
 * Symbol: func_0C6450
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_001EA9B0 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_12BC10 reports failure.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C71D8
 */
extern unsigned char D_001EA9B0;
extern int func_12BB90(int a0);
extern int func_12B448(int a0);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D4238(int a0);
extern int func_12BC10(void);
extern int func_12BCB0(void);
extern void func_12BF50(void);
extern void func_12BFA8(int a0);
extern int func_0D46F0(int key, int state, int arg);
extern void func_12E678(int *p, int a1);
extern void func_12E6A8(char *record);

void func_0C6450(int *o)
{
    if (func_12BB90(1) != 0) {
        func_0D4200(0, (const char *)(func_12B448(0x1AB8)), 0, 0);
        func_0D4238(4);
    } else if (func_12BC10() != 0) {
        if (D_001EA9B0 != 0) {
            func_12BCB0();
            func_12BF50();
            func_12E678(o, 0x16);
        } else {
            func_0D46F0(2, 0x1ABA, 0x164B);
            func_12BCB0();
            func_12BF50();
            func_12BFA8(1);
            func_12E6A8((char *)o);
        }
    } else {
        func_12E678(o, 8);
    }
}
