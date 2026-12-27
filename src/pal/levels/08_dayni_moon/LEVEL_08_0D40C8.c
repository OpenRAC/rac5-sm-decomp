/* RAC5 role
 * Symbol: func_0D40C8
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_00249A70 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_1441B0 reports failure.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D4E50
 */
extern unsigned char D_00249A70;
extern int func_144130(int a0);
extern int func_1439E8(int a0);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E1F48(int a0);
extern int func_1441B0(void);
extern int func_144250(void);
extern void func_1444F0(void);
extern void func_144548(int a0);
extern int func_0E2410(int key, int state, int arg);
extern void func_146C18(int *p, int a1);
extern void func_146C48(char *record);

void func_0D40C8(int *o)
{
    if (func_144130(1) != 0) {
        func_0E1F10(0, (const char *)(func_1439E8(0x1AB8)), 0, 0);
        func_0E1F48(4);
    } else if (func_1441B0() != 0) {
        if (D_00249A70 != 0) {
            func_144250();
            func_1444F0();
            func_146C18(o, 0x16);
        } else {
            func_0E2410(2, 0x1ABA, 0x164B);
            func_144250();
            func_1444F0();
            func_144548(1);
            func_146C48((char *)o);
        }
    } else {
        func_146C18(o, 8);
    }
}
