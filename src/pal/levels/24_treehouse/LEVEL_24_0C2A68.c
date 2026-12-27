/* RAC5 role
 * Symbol: func_0C2A68
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_001D1830 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_128778 reports failure.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C3790
 */
extern unsigned char D_001D1830;
extern int func_1286F8(int a0);
extern int func_127FB0(int a0);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(int a0);
extern int func_128778(void);
extern int func_128818(void);
extern void func_128AB8(void);
extern void func_128B10(int a0);
extern int func_0D0DA8(int key, int state, int arg);
extern void func_12B1E0(int *p, int a1);
extern void func_12B210(char *record);

void func_0C2A68(int *o)
{
    if (func_1286F8(1) != 0) {
        func_0D08A8(0, (const char *)(func_127FB0(0x1AB8)), 0, 0);
        func_0D08E0(4);
    } else if (func_128778() != 0) {
        if (D_001D1830 != 0) {
            func_128818();
            func_128AB8();
            func_12B1E0(o, 0x16);
        } else {
            func_0D0DA8(2, 0x1ABA, 0x164B);
            func_128818();
            func_128AB8();
            func_128B10(1);
            func_12B210((char *)o);
        }
    } else {
        func_12B1E0(o, 8);
    }
}
