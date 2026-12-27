/* RAC5 role
 * Symbol: func_0C61E0
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_001EA9B0 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C6F68
 */
extern unsigned char D_001EA9B0;

extern int func_12BB90(int arg);
extern int func_12B448(int id);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D4238(int a);
extern int func_12BC10(void);
extern int func_12BCB0(void);
extern void func_12BF50(void);
extern void func_12E678(int *p, int a1);
extern int func_0D46F0(int key, int state, int arg);
extern void func_12BFA8(int value);
extern void func_12E6A8(char *record);

void func_0C61E0(int *o)
{
    if (func_12BB90(1) != 0) {
        func_0D4200(0, (const char *)(func_12B448(0x1A9C)), 0, 0);
        func_0D4238(4);
    } else if (func_12BC10() != 0) {
        if (D_001EA9B0 != 0) {
            func_12BCB0();
            func_12BF50();
            func_12E678(o, 0x15);
        } else {
            func_0D46F0(2, 0x1A9D, 0x164B);
            func_12BCB0();
            func_12BF50();
            func_12BFA8(1);
            func_12E6A8((char *)o);
        }
    } else {
        func_12BFA8(1);
        func_12E678(o, 0x1D);
    }
}
