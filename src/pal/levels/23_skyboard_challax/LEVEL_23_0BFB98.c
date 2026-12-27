/* RAC5 role
 * Symbol: func_0BFB98
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_124420 reads the result after func_124370 clears. Only the zero path
 *   calls func_0193B8 with the value from func_025998.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C08B0
 */
extern unsigned char D_001D3FC8;
extern unsigned char D_001C281C;

extern int func_124370(int a);
extern int func_123C28(int id);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a);
extern int func_124420(void);
extern int func_0CE270(int a, int b, int c);
extern int func_124490(void);
extern void func_124730(void);
extern void func_126E58(int *p, int a);
extern void func_124788(int a);
extern void func_025E90(void);
extern int func_1248F8(int a, int unused);
extern int func_124508(void);
extern void func_025748(void);
extern int func_025998(void);
extern int func_0193B8(int a, int b);
extern void func_126E88(int *p);

void func_0BFB98(int *p)
{
    if (func_124370(1) != 0) {
        func_0CDD80(0, (const char *)(func_123C28(0x1AB0)), 0, 0);
        func_0CDDB8(4);
    } else if (func_124420() != 0) {
        func_0CE270(2, 0x1AAF, 0x164B);
        func_124490();
        func_124730();
        D_001D3FC8 = 1;
        func_126E58(p, 0x1E);
        func_124788(1);
    } else {
        func_025E90();
        func_1248F8(0, 1);
        D_001C281C = 0;
        func_124508();
        func_025748();
        func_0193B8(func_025998(), 0);
        func_124788(1);
        func_126E88(p);
    }
}
