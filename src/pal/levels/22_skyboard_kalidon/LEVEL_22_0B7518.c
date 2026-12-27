/* RAC5 role
 * Symbol: func_0B7518
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_10A0C8 keeps 0x1AB4 visible. When func_10A148 signals failure,
 *   D_0015FF30 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B8230
 */
extern unsigned char D_0015FF30;
extern int func_10A0C8(int a0);
extern int func_109980(int a0);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a0);
extern int func_10A148(void);
extern int func_10A1E8(void);
extern void func_10A488(void);
extern void func_10A4E0(int value);
extern void func_10CBB0(int *p, int a1);
extern void func_10CBE0(char *record);
extern int func_0C5980(int key, int state, int arg);

void func_0B7518(char *obj)
{
    if (func_10A0C8(1) != 0) {
        func_0C5490(0, (const char *)(func_109980(0x1AB4)), 0, 0);
        func_0C54C8(4);
        return;
    }
    if (func_10A148() != 0) {
        if (D_0015FF30 != 0) {
            func_10A1E8();
            func_10A488();
            func_10CBB0((int *)obj, 0x14);
        } else {
            func_0C5980(2, 0x1AB7, 0x164B);
            func_10A1E8();
            func_10A488();
            func_10A4E0(1);
            func_10CBE0(obj);
        }
    } else {
        func_10CBB0((int *)obj, 8);
    }
}
