/* RAC5 role
 * Symbol: func_0C8F30
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_00200BB0 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C9CB8
 */
extern unsigned char D_00200BB0;

extern int func_132BF8(int arg);
extern int func_1324B0(int id);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6F88(int a);
extern int func_132C78(void);
extern int func_132D18(void);
extern void func_132FB8(void);
extern void func_1356E0(int *p, int a1);
extern int func_0D7440(int key, int state, int arg);
extern void func_133010(int value);
extern void func_135710(char *record);

void func_0C8F30(int *o)
{
    if (func_132BF8(1) != 0) {
        func_0D6F50(0, (const char *)(func_1324B0(0x1A9C)), 0, 0);
        func_0D6F88(4);
    } else if (func_132C78() != 0) {
        if (D_00200BB0 != 0) {
            func_132D18();
            func_132FB8();
            func_1356E0(o, 0x15);
        } else {
            func_0D7440(2, 0x1A9D, 0x164B);
            func_132D18();
            func_132FB8();
            func_133010(1);
            func_135710((char *)o);
        }
    } else {
        func_133010(1);
        func_1356E0(o, 0x1D);
    }
}
