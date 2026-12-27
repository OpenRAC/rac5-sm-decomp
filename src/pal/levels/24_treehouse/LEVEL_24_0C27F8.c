/* RAC5 role
 * Symbol: func_0C27F8
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_001D1830 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C3520
 */
extern unsigned char D_001D1830;

extern int func_1286F8(int arg);
extern int func_127FB0(int id);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(int a);
extern int func_128778(void);
extern int func_128818(void);
extern void func_128AB8(void);
extern void func_12B1E0(int *p, int a1);
extern int func_0D0DA8(int key, int state, int arg);
extern void func_128B10(int value);
extern void func_12B210(char *record);

void func_0C27F8(int *o)
{
    if (func_1286F8(1) != 0) {
        func_0D08A8(0, (const char *)(func_127FB0(0x1A9C)), 0, 0);
        func_0D08E0(4);
    } else if (func_128778() != 0) {
        if (D_001D1830 != 0) {
            func_128818();
            func_128AB8();
            func_12B1E0(o, 0x15);
        } else {
            func_0D0DA8(2, 0x1A9D, 0x164B);
            func_128818();
            func_128AB8();
            func_128B10(1);
            func_12B210((char *)o);
        }
    } else {
        func_128B10(1);
        func_12B1E0(o, 0x1D);
    }
}
