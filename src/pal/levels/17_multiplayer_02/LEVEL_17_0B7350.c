/* RAC5 role
 * Symbol: func_0B7350
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_001A2228 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_10F070 reports failure.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B8048
 */
extern unsigned char D_001A2228;
extern int func_10EFF0(int a0);
extern int func_10E8A8(int a0);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a0);
extern int func_10F070(void);
extern int func_10F110(void);
extern void func_10F2E8(void);
extern void func_10F310(int a0);
extern int func_0C6078(int key, int state, int arg);
extern void func_111328(int *p, int a1);
extern void func_111358(char *record);

void func_0B7350(int *o)
{
    if (func_10EFF0(1) != 0) {
        func_0C5B88(0, (const char *)(func_10E8A8(0x1AB8)), 0, 0);
        func_0C5BC0(4);
    } else if (func_10F070() != 0) {
        if (D_001A2228 != 0) {
            func_10F110();
            func_10F2E8();
            func_111328(o, 0x16);
        } else {
            func_0C6078(2, 0x1ABA, 0x164B);
            func_10F110();
            func_10F2E8();
            func_10F310(1);
            func_111358((char *)o);
        }
    } else {
        func_111328(o, 8);
    }
}
