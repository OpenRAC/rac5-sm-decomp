/* RAC5 role
 * Symbol: func_0B6B78
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_001B00A8 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B7870
 */
extern unsigned char D_001B00A8;

extern int func_10E728(int arg);
extern int func_10DFE0(int id);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a);
extern int func_10E7A8(void);
extern int func_10E848(void);
extern void func_10EA20(void);
extern void func_110A60(int *p, int a1);
extern int func_0C5B10(int key, int state, int arg);
extern void func_10EA48(int value);
extern void func_110A90(char *record);

void func_0B6B78(int *o)
{
    if (func_10E728(1) != 0) {
        func_0C5620(0, (const char *)(func_10DFE0(0x1A9C)), 0, 0);
        func_0C5658(4);
    } else if (func_10E7A8() != 0) {
        if (D_001B00A8 != 0) {
            func_10E848();
            func_10EA20();
            func_110A60(o, 0x15);
        } else {
            func_0C5B10(2, 0x1A9D, 0x164B);
            func_10E848();
            func_10EA20();
            func_10EA48(1);
            func_110A90((char *)o);
        }
    } else {
        func_10EA48(1);
        func_110A60(o, 0x1D);
    }
}
