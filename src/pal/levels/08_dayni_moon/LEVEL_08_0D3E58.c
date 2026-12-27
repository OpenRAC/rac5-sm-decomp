/* RAC5 role
 * Symbol: func_0D3E58
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_00249A70 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D4BE0
 */
extern unsigned char D_00249A70;

extern int func_144130(int arg);
extern int func_1439E8(int id);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E1F48(int a);
extern int func_1441B0(void);
extern int func_144250(void);
extern void func_1444F0(void);
extern void func_146C18(int *p, int a1);
extern int func_0E2410(int key, int state, int arg);
extern void func_144548(int value);
extern void func_146C48(char *record);

void func_0D3E58(int *o)
{
    if (func_144130(1) != 0) {
        func_0E1F10(0, (const char *)(func_1439E8(0x1A9C)), 0, 0);
        func_0E1F48(4);
    } else if (func_1441B0() != 0) {
        if (D_00249A70 != 0) {
            func_144250();
            func_1444F0();
            func_146C18(o, 0x15);
        } else {
            func_0E2410(2, 0x1A9D, 0x164B);
            func_144250();
            func_1444F0();
            func_144548(1);
            func_146C48((char *)o);
        }
    } else {
        func_144548(1);
        func_146C18(o, 0x1D);
    }
}
