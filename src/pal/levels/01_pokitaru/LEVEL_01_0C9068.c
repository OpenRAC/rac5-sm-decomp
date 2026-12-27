/* RAC5 role
 * Symbol: func_0C9068
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_132BF8 keeps 0x1AB4 visible. When func_132C78 signals failure,
 *   D_00200BB0 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C9DF0
 */
extern unsigned char D_00200BB0;
extern int func_132BF8(int a0);
extern int func_1324B0(int a0);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6F88(int a0);
extern int func_132C78(void);
extern int func_132D18(void);
extern void func_132FB8(void);
extern void func_133010(int value);
extern void func_1356E0(int *p, int a1);
extern void func_135710(char *record);
extern int func_0D7440(int key, int state, int arg);

void func_0C9068(char *obj)
{
    if (func_132BF8(1) != 0) {
        func_0D6F50(0, (const char *)(func_1324B0(0x1AB4)), 0, 0);
        func_0D6F88(4);
        return;
    }
    if (func_132C78() != 0) {
        if (D_00200BB0 != 0) {
            func_132D18();
            func_132FB8();
            func_1356E0((int *)obj, 0x14);
        } else {
            func_0D7440(2, 0x1AB7, 0x164B);
            func_132D18();
            func_132FB8();
            func_133010(1);
            func_135710(obj);
        }
    } else {
        func_1356E0((int *)obj, 8);
    }
}
