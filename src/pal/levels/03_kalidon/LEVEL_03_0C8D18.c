/* RAC5 role
 * Symbol: func_0C8D18
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_00219230 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C9AA0
 */
extern unsigned char D_00219230;

extern int func_130FC0(int arg);
extern int func_130878(int id);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6D70(int a);
extern int func_131040(void);
extern int func_1310E0(void);
extern void func_131380(void);
extern void func_133AA8(int *p, int a1);
extern int func_0D7228(int key, int state, int arg);
extern void func_1313D8(int value);
extern void func_133AD8(char *record);

void func_0C8D18(int *o)
{
    if (func_130FC0(1) != 0) {
        func_0D6D38(0, (const char *)(func_130878(0x1A9C)), 0, 0);
        func_0D6D70(4);
    } else if (func_131040() != 0) {
        if (D_00219230 != 0) {
            func_1310E0();
            func_131380();
            func_133AA8(o, 0x15);
        } else {
            func_0D7228(2, 0x1A9D, 0x164B);
            func_1310E0();
            func_131380();
            func_1313D8(1);
            func_133AD8((char *)o);
        }
    } else {
        func_1313D8(1);
        func_133AA8(o, 0x1D);
    }
}
