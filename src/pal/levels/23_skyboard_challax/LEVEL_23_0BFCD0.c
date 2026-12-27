/* RAC5 role
 * Symbol: func_0BFCD0
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_001D3FB0 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C09E8
 */
extern unsigned char D_001D3FB0;

extern int func_124370(int arg);
extern int func_123C28(int id);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a);
extern int func_1243F0(void);
extern int func_124490(void);
extern void func_124730(void);
extern void func_126E58(int *p, int a1);
extern int func_0CE270(int key, int state, int arg);
extern void func_124788(int value);
extern void func_126E88(char *record);

void func_0BFCD0(int *o)
{
    if (func_124370(1) != 0) {
        func_0CDD80(0, (const char *)(func_123C28(0x1A9C)), 0, 0);
        func_0CDDB8(4);
    } else if (func_1243F0() != 0) {
        if (D_001D3FB0 != 0) {
            func_124490();
            func_124730();
            func_126E58(o, 0x15);
        } else {
            func_0CE270(2, 0x1A9D, 0x164B);
            func_124490();
            func_124730();
            func_124788(1);
            func_126E88((char *)o);
        }
    } else {
        func_124788(1);
        func_126E58(o, 0x1D);
    }
}
