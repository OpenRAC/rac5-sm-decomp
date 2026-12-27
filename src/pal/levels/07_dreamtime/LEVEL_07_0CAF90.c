/* RAC5 role
 * Symbol: func_0CAF90
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_00214EB0 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CBD18
 */
extern unsigned char D_00214EB0;

extern int func_135BF8(int arg);
extern int func_1354B0(int id);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int a);
extern int func_135C78(void);
extern int func_135D18(void);
extern void func_135FB8(void);
extern void func_1386E0(int *p, int a1);
extern int func_0D94A0(int key, int state, int arg);
extern void func_136010(int value);
extern void func_138710(char *record);

void func_0CAF90(int *o)
{
    if (func_135BF8(1) != 0) {
        func_0D8FB0(0, (const char *)(func_1354B0(0x1A9C)), 0, 0);
        func_0D8FE8(4);
    } else if (func_135C78() != 0) {
        if (D_00214EB0 != 0) {
            func_135D18();
            func_135FB8();
            func_1386E0(o, 0x15);
        } else {
            func_0D94A0(2, 0x1A9D, 0x164B);
            func_135D18();
            func_135FB8();
            func_136010(1);
            func_138710((char *)o);
        }
    } else {
        func_136010(1);
        func_1386E0(o, 0x1D);
    }
}
