/* RAC5 role
 * Symbol: func_0BFE08
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_124370 keeps 0x1AB4 visible. When func_1243F0 signals failure,
 *   D_001D3FB0 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C0B20
 */
extern unsigned char D_001D3FB0;
extern int func_124370(int a0);
extern int func_123C28(int a0);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a0);
extern int func_1243F0(void);
extern int func_124490(void);
extern void func_124730(void);
extern void func_124788(int value);
extern void func_126E58(int *p, int a1);
extern void func_126E88(char *record);
extern int func_0CE270(int key, int state, int arg);

void func_0BFE08(char *obj)
{
    if (func_124370(1) != 0) {
        func_0CDD80(0, (const char *)(func_123C28(0x1AB4)), 0, 0);
        func_0CDDB8(4);
        return;
    }
    if (func_1243F0() != 0) {
        if (D_001D3FB0 != 0) {
            func_124490();
            func_124730();
            func_126E58((int *)obj, 0x14);
        } else {
            func_0CE270(2, 0x1AB7, 0x164B);
            func_124490();
            func_124730();
            func_124788(1);
            func_126E88(obj);
        }
    } else {
        func_126E58((int *)obj, 8);
    }
}
