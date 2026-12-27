/* RAC5 role
 * Symbol: func_0BE700
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_124370 checks for a busy card. D_001D3FB0 selects the alternate route
 *   after func_0CD888 returns one.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BF418
 */
extern unsigned char D_001D3FB0;
extern int D_001D4014;

extern int func_124370(int a);
extern int func_124558(int a);
extern void func_126E40(void *o, int state);
extern void func_126E58(void *o, int state);
extern int func_123C28(int id);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a);
extern int func_0CD888(void);
extern int func_0CD898(void);
extern void func_0CDB60(int a);

void func_0BE700(void *o)
{
    int a;
    int b;

    if (func_124370(1)) {
        func_126E40(o, 0x1C);
        return;
    }
    if (func_124558(0)) {
        func_126E58(o, 0x1D);
        return;
    }
    a = func_123C28(0x1AA1);
    b = func_123C28(0x164B);
    func_0CDD80(1, (const char *)a, (const char *)b, 0);
    func_0CDDB8(0xA);
    a = func_0CD888();
    if (func_0CD898() != 0) {
        switch (a) {
        case 1:
            func_0CDB60(0);
            if (D_001D3FB0 != 0) {
                D_001D4014 = 0x1A;
                func_126E58(o, 0x13);
            } else {
                func_126E58(o, 0x1E);
            }
            break;
        case 2:
            func_0CDB60(0);
            func_126E58(o, 0x1E);
            break;
        }
    }
}
