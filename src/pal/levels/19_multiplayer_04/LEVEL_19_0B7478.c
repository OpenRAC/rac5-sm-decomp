/* RAC5 role
 * Symbol: func_0B7478
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_001AFDA8 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B8170
 */
extern unsigned char D_001AFDA8;

extern int func_110118(int arg);
extern int func_10F9D0(int id);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a);
extern int func_110198(void);
extern int func_110238(void);
extern void func_110410(void);
extern void func_112450(int *p, int a1);
extern int func_0C6410(int key, int state, int arg);
extern void func_110438(int value);
extern void func_112480(char *record);

void func_0B7478(int *o)
{
    if (func_110118(1) != 0) {
        func_0C5F20(0, (const char *)(func_10F9D0(0x1A9C)), 0, 0);
        func_0C5F58(4);
    } else if (func_110198() != 0) {
        if (D_001AFDA8 != 0) {
            func_110238();
            func_110410();
            func_112450(o, 0x15);
        } else {
            func_0C6410(2, 0x1A9D, 0x164B);
            func_110238();
            func_110410();
            func_110438(1);
            func_112480((char *)o);
        }
    } else {
        func_110438(1);
        func_112450(o, 0x1D);
    }
}
