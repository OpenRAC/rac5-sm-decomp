/* RAC5 role
 * Symbol: func_0CB0C8
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_135BF8 keeps 0x1AB4 visible. When func_135C78 signals failure,
 *   D_00214EB0 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CBE50
 */
extern unsigned char D_00214EB0;
extern int func_135BF8(int a0);
extern int func_1354B0(int a0);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int a0);
extern int func_135C78(void);
extern int func_135D18(void);
extern void func_135FB8(void);
extern void func_136010(int value);
extern void func_1386E0(int *p, int a1);
extern void func_138710(char *record);
extern int func_0D94A0(int key, int state, int arg);

void func_0CB0C8(char *obj)
{
    if (func_135BF8(1) != 0) {
        func_0D8FB0(0, (const char *)(func_1354B0(0x1AB4)), 0, 0);
        func_0D8FE8(4);
        return;
    }
    if (func_135C78() != 0) {
        if (D_00214EB0 != 0) {
            func_135D18();
            func_135FB8();
            func_1386E0((int *)obj, 0x14);
        } else {
            func_0D94A0(2, 0x1AB7, 0x164B);
            func_135D18();
            func_135FB8();
            func_136010(1);
            func_138710(obj);
        }
    } else {
        func_1386E0((int *)obj, 8);
    }
}
