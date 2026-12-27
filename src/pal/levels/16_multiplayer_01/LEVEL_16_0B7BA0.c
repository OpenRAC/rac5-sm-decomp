/* RAC5 role
 * Symbol: func_0B7BA0
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_001AEC28 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B8898
 */
extern unsigned char D_001AEC28;

extern int func_10FA78(int arg);
extern int func_10F330(int id);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a);
extern int func_10FAF8(void);
extern int func_10FB98(void);
extern void func_10FD70(void);
extern void func_111DB0(int *p, int a1);
extern int func_0C6B38(int key, int state, int arg);
extern void func_10FD98(int value);
extern void func_111DE0(char *record);

void func_0B7BA0(int *o)
{
    if (func_10FA78(1) != 0) {
        func_0C6648(0, (const char *)(func_10F330(0x1A9C)), 0, 0);
        func_0C6680(4);
    } else if (func_10FAF8() != 0) {
        if (D_001AEC28 != 0) {
            func_10FB98();
            func_10FD70();
            func_111DB0(o, 0x15);
        } else {
            func_0C6B38(2, 0x1A9D, 0x164B);
            func_10FB98();
            func_10FD70();
            func_10FD98(1);
            func_111DE0((char *)o);
        }
    } else {
        func_10FD98(1);
        func_111DB0(o, 0x1D);
    }
}
