/* RAC5 role
 * Symbol: func_0B7218
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_10EFF0 keeps 0x1AB4 visible. When func_10F070 signals failure,
 *   D_001A2228 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B7F10
 */
extern unsigned char D_001A2228;
extern int func_10EFF0(int a0);
extern int func_10E8A8(int a0);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a0);
extern int func_10F070(void);
extern int func_10F110(void);
extern void func_10F2E8(void);
extern void func_10F310(int value);
extern void func_111328(int *p, int a1);
extern void func_111358(char *record);
extern int func_0C6078(int key, int state, int arg);

void func_0B7218(char *obj)
{
    if (func_10EFF0(1) != 0) {
        func_0C5B88(0, (const char *)(func_10E8A8(0x1AB4)), 0, 0);
        func_0C5BC0(4);
        return;
    }
    if (func_10F070() != 0) {
        if (D_001A2228 != 0) {
            func_10F110();
            func_10F2E8();
            func_111328((int *)obj, 0x14);
        } else {
            func_0C6078(2, 0x1AB7, 0x164B);
            func_10F110();
            func_10F2E8();
            func_10F310(1);
            func_111358(obj);
        }
    } else {
        func_111328((int *)obj, 8);
    }
}
