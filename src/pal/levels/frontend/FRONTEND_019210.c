/* RAC5 role
 * Symbol: func_019210
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_00030438 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_020638 reports failure.
 * Scope: SCES_550.19, FRONTEND.REL + 0x01A388
 */
extern unsigned char D_00030438;
extern int func_0205B8(int a0);
extern int func_01F778(int a0);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(int a0);
extern int func_020638(void);
extern int func_0206D8(void);
extern void func_020988(void);
extern void func_0209E0(int a0);
extern int func_015308(int key, int state, int arg);
extern void func_0229A0(int *p, int a1);
extern void func_0229D0(char *record);

void func_019210(int *o)
{
    if (func_0205B8(1) != 0) {
        func_0140E0(0, (const char *)(func_01F778(0x1AB8)), 0, 0);
        func_014118(4);
    } else if (func_020638() != 0) {
        if (D_00030438 != 0) {
            func_0206D8();
            func_020988();
            func_0229A0(o, 0x16);
        } else {
            func_015308(2, 0x1ABA, 0x164B);
            func_0206D8();
            func_020988();
            func_0209E0(1);
            func_0229D0((char *)o);
        }
    } else {
        func_0229A0(o, 8);
    }
}
