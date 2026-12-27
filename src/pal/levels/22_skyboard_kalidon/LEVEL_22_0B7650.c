/* RAC5 role
 * Symbol: func_0B7650
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_0015FF30 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_10A148 reports failure.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B8368
 */
extern unsigned char D_0015FF30;
extern int func_10A0C8(int a0);
extern int func_109980(int a0);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a0);
extern int func_10A148(void);
extern int func_10A1E8(void);
extern void func_10A488(void);
extern void func_10A4E0(int a0);
extern int func_0C5980(int key, int state, int arg);
extern void func_10CBB0(int *p, int a1);
extern void func_10CBE0(char *record);

void func_0B7650(int *o)
{
    if (func_10A0C8(1) != 0) {
        func_0C5490(0, (const char *)(func_109980(0x1AB8)), 0, 0);
        func_0C54C8(4);
    } else if (func_10A148() != 0) {
        if (D_0015FF30 != 0) {
            func_10A1E8();
            func_10A488();
            func_10CBB0(o, 0x16);
        } else {
            func_0C5980(2, 0x1ABA, 0x164B);
            func_10A1E8();
            func_10A488();
            func_10A4E0(1);
            func_10CBE0((char *)o);
        }
    } else {
        func_10CBB0(o, 8);
    }
}
