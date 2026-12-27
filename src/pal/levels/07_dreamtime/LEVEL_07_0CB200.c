/* RAC5 role
 * Symbol: func_0CB200
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_00214EB0 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_135C78 reports failure.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CBF88
 */
extern unsigned char D_00214EB0;
extern int func_135BF8(int a0);
extern int func_1354B0(int a0);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int a0);
extern int func_135C78(void);
extern int func_135D18(void);
extern void func_135FB8(void);
extern void func_136010(int a0);
extern int func_0D94A0(int key, int state, int arg);
extern void func_1386E0(int *p, int a1);
extern void func_138710(char *record);

void func_0CB200(int *o)
{
    if (func_135BF8(1) != 0) {
        func_0D8FB0(0, (const char *)(func_1354B0(0x1AB8)), 0, 0);
        func_0D8FE8(4);
    } else if (func_135C78() != 0) {
        if (D_00214EB0 != 0) {
            func_135D18();
            func_135FB8();
            func_1386E0(o, 0x16);
        } else {
            func_0D94A0(2, 0x1ABA, 0x164B);
            func_135D18();
            func_135FB8();
            func_136010(1);
            func_138710((char *)o);
        }
    } else {
        func_1386E0(o, 8);
    }
}
