/* RAC5 role
 * Symbol: func_0B65D0
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_10FA78 checks for a busy card. D_001AEC28 selects the alternate route
 *   after func_0C6150 returns one.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B72C8
 */
extern unsigned char D_001AEC28;
extern int D_001AEC8C;

extern int func_10FA78(int a);
extern int func_10FC58(int a);
extern void func_111D98(void *o, int state);
extern void func_111DB0(void *o, int state);
extern int func_10F330(int id);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a);
extern int func_0C6150(void);
extern int func_0C6160(void);
extern void func_0C6428(int a);

void func_0B65D0(void *o)
{
    int a;
    int b;

    if (func_10FA78(1)) {
        func_111D98(o, 0x1C);
        return;
    }
    if (func_10FC58(0)) {
        func_111DB0(o, 0x1D);
        return;
    }
    a = func_10F330(0x1AA1);
    b = func_10F330(0x164B);
    func_0C6648(1, (const char *)a, (const char *)b, 0);
    func_0C6680(0xA);
    a = func_0C6150();
    if (func_0C6160() != 0) {
        switch (a) {
        case 1:
            func_0C6428(0);
            if (D_001AEC28 != 0) {
                D_001AEC8C = 0x1A;
                func_111DB0(o, 0x13);
            } else {
                func_111DB0(o, 0x1E);
            }
            break;
        case 2:
            func_0C6428(0);
            func_111DB0(o, 0x1E);
            break;
        }
    }
}
