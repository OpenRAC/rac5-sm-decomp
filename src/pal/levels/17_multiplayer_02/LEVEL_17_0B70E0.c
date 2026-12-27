/* RAC5 role
 * Symbol: func_0B70E0
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_001A2228 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B7DD8
 */
extern unsigned char D_001A2228;

extern int func_10EFF0(int arg);
extern int func_10E8A8(int id);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a);
extern int func_10F070(void);
extern int func_10F110(void);
extern void func_10F2E8(void);
extern void func_111328(int *p, int a1);
extern int func_0C6078(int key, int state, int arg);
extern void func_10F310(int value);
extern void func_111358(char *record);

void func_0B70E0(int *o)
{
    if (func_10EFF0(1) != 0) {
        func_0C5B88(0, (const char *)(func_10E8A8(0x1A9C)), 0, 0);
        func_0C5BC0(4);
    } else if (func_10F070() != 0) {
        if (D_001A2228 != 0) {
            func_10F110();
            func_10F2E8();
            func_111328(o, 0x15);
        } else {
            func_0C6078(2, 0x1A9D, 0x164B);
            func_10F110();
            func_10F2E8();
            func_10F310(1);
            func_111358((char *)o);
        }
    } else {
        func_10F310(1);
        func_111328(o, 0x1D);
    }
}
