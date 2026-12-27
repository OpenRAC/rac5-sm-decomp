/* RAC5 role
 * Symbol: func_0CF840
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_00215B70 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D05C8
 */
extern unsigned char D_00215B70;

extern int func_138FA8(int arg);
extern int func_138860(int id);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DD918(int a);
extern int func_139028(void);
extern int func_1390C8(void);
extern void func_139368(void);
extern void func_13BA90(int *p, int a1);
extern int func_0DDDD0(int key, int state, int arg);
extern void func_1393C0(int value);
extern void func_13BAC0(char *record);

void func_0CF840(int *o)
{
    if (func_138FA8(1) != 0) {
        func_0DD8E0(0, (const char *)(func_138860(0x1A9C)), 0, 0);
        func_0DD918(4);
    } else if (func_139028() != 0) {
        if (D_00215B70 != 0) {
            func_1390C8();
            func_139368();
            func_13BA90(o, 0x15);
        } else {
            func_0DDDD0(2, 0x1A9D, 0x164B);
            func_1390C8();
            func_139368();
            func_1393C0(1);
            func_13BAC0((char *)o);
        }
    } else {
        func_1393C0(1);
        func_13BA90(o, 0x1D);
    }
}
