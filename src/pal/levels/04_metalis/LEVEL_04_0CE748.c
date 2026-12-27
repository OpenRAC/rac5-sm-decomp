/* RAC5 role
 * Symbol: func_0CE748
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_0021A070 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CF4D0
 */
extern unsigned char D_0021A070;

extern int func_13F078(int arg);
extern int func_13E930(int id);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(int a);
extern int func_13F0F8(void);
extern int func_13F198(void);
extern void func_13F438(void);
extern void func_141B60(int *p, int a1);
extern int func_0DCD00(int key, int state, int arg);
extern void func_13F490(int value);
extern void func_141B90(char *record);

void func_0CE748(int *o)
{
    if (func_13F078(1) != 0) {
        func_0DC800(0, (const char *)(func_13E930(0x1A9C)), 0, 0);
        func_0DC838(4);
    } else if (func_13F0F8() != 0) {
        if (D_0021A070 != 0) {
            func_13F198();
            func_13F438();
            func_141B60(o, 0x15);
        } else {
            func_0DCD00(2, 0x1A9D, 0x164B);
            func_13F198();
            func_13F438();
            func_13F490(1);
            func_141B90((char *)o);
        }
    } else {
        func_13F490(1);
        func_141B60(o, 0x1D);
    }
}
