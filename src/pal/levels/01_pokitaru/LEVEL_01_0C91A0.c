/* RAC5 role
 * Symbol: func_0C91A0
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_00200BB0 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_132C78 reports failure.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C9F28
 */
extern unsigned char D_00200BB0;
extern int func_132BF8(int a0);
extern int func_1324B0(int a0);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6F88(int a0);
extern int func_132C78(void);
extern int func_132D18(void);
extern void func_132FB8(void);
extern void func_133010(int a0);
extern int func_0D7440(int key, int state, int arg);
extern void func_1356E0(int *p, int a1);
extern void func_135710(char *record);

void func_0C91A0(int *o)
{
    if (func_132BF8(1) != 0) {
        func_0D6F50(0, (const char *)(func_1324B0(0x1AB8)), 0, 0);
        func_0D6F88(4);
    } else if (func_132C78() != 0) {
        if (D_00200BB0 != 0) {
            func_132D18();
            func_132FB8();
            func_1356E0(o, 0x16);
        } else {
            func_0D7440(2, 0x1ABA, 0x164B);
            func_132D18();
            func_132FB8();
            func_133010(1);
            func_135710((char *)o);
        }
    } else {
        func_1356E0(o, 8);
    }
}
