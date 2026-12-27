/* RAC5 role
 * Symbol: func_0BFF40
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_001D3FB0 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_1243F0 reports failure.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C0C58
 */
extern unsigned char D_001D3FB0;
extern int func_124370(int a0);
extern int func_123C28(int a0);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a0);
extern int func_1243F0(void);
extern int func_124490(void);
extern void func_124730(void);
extern void func_124788(int a0);
extern int func_0CE270(int key, int state, int arg);
extern void func_126E58(int *p, int a1);
extern void func_126E88(char *record);

void func_0BFF40(int *o)
{
    if (func_124370(1) != 0) {
        func_0CDD80(0, (const char *)(func_123C28(0x1AB8)), 0, 0);
        func_0CDDB8(4);
    } else if (func_1243F0() != 0) {
        if (D_001D3FB0 != 0) {
            func_124490();
            func_124730();
            func_126E58(o, 0x16);
        } else {
            func_0CE270(2, 0x1ABA, 0x164B);
            func_124490();
            func_124730();
            func_124788(1);
            func_126E88((char *)o);
        }
    } else {
        func_126E58(o, 8);
    }
}
