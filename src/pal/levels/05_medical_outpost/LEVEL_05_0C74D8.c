/* RAC5 role
 * Symbol: func_0C74D8
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_001EFF30 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C8250
 */
extern unsigned char D_001EFF30;

extern int func_12E570(int arg);
extern int func_12DE28(int id);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D5530(int a);
extern int func_12E5F0(void);
extern int func_12E690(void);
extern void func_12E930(void);
extern void func_131058(int *p, int a1);
extern int func_0D59E8(int key, int state, int arg);
extern void func_12E988(int value);
extern void func_131088(char *record);

void func_0C74D8(int *o)
{
    if (func_12E570(1) != 0) {
        func_0D54F8(0, (const char *)(func_12DE28(0x1A9C)), 0, 0);
        func_0D5530(4);
    } else if (func_12E5F0() != 0) {
        if (D_001EFF30 != 0) {
            func_12E690();
            func_12E930();
            func_131058(o, 0x15);
        } else {
            func_0D59E8(2, 0x1A9D, 0x164B);
            func_12E690();
            func_12E930();
            func_12E988(1);
            func_131088((char *)o);
        }
    } else {
        func_12E988(1);
        func_131058(o, 0x1D);
    }
}
