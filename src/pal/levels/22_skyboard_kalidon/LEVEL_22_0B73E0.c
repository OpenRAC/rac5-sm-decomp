/* RAC5 role
 * Symbol: func_0B73E0
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_0015FF30 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B80F8
 */
extern unsigned char D_0015FF30;

extern int func_10A0C8(int arg);
extern int func_109980(int id);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a);
extern int func_10A148(void);
extern int func_10A1E8(void);
extern void func_10A488(void);
extern void func_10CBB0(int *p, int a1);
extern int func_0C5980(int key, int state, int arg);
extern void func_10A4E0(int value);
extern void func_10CBE0(char *record);

void func_0B73E0(int *o)
{
    if (func_10A0C8(1) != 0) {
        func_0C5490(0, (const char *)(func_109980(0x1A9C)), 0, 0);
        func_0C54C8(4);
    } else if (func_10A148() != 0) {
        if (D_0015FF30 != 0) {
            func_10A1E8();
            func_10A488();
            func_10CBB0(o, 0x15);
        } else {
            func_0C5980(2, 0x1A9D, 0x164B);
            func_10A1E8();
            func_10A488();
            func_10A4E0(1);
            func_10CBE0((char *)o);
        }
    } else {
        func_10A4E0(1);
        func_10CBB0(o, 0x1D);
    }
}
