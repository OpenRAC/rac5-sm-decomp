/* RAC5 role
 * Symbol: func_0CA370
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_00209BB0 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CB0F8
 */
extern unsigned char D_00209BB0;

extern int func_130A58(int arg);
extern int func_130310(int id);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D83C8(int a);
extern int func_130AD8(void);
extern int func_130B78(void);
extern void func_130E18(void);
extern void func_133560(int *p, int a1);
extern int func_0D8880(int key, int state, int arg);
extern void func_130E70(int value);
extern void func_133590(char *record);

void func_0CA370(int *o)
{
    if (func_130A58(1) != 0) {
        func_0D8390(0, (const char *)(func_130310(0x1A9C)), 0, 0);
        func_0D83C8(4);
    } else if (func_130AD8() != 0) {
        if (D_00209BB0 != 0) {
            func_130B78();
            func_130E18();
            func_133560(o, 0x15);
        } else {
            func_0D8880(2, 0x1A9D, 0x164B);
            func_130B78();
            func_130E18();
            func_130E70(1);
            func_133590((char *)o);
        }
    } else {
        func_130E70(1);
        func_133560(o, 0x1D);
    }
}
