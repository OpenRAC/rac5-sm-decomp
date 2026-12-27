/* RAC5 role
 * Symbol: func_0C5718
 * Name: ResolvePauseChoice
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Closes the dialog on either answer and requests state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001B311C selects func_1258E0 or func_1258E8 after acceptance. Both
 *   resolve to empty functions in the corresponding USA module.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0C64E8
 */
extern long func_0C6150(void);
extern void func_0C6428(int a);
extern void func_018B98(int a, int b);
extern unsigned char D_001B311C;
extern void func_1258E0(void);
extern void func_1258E8(void);
extern void func_0C6680(int a);

void func_0C5718(int arg) {
    long v = func_0C6150();

    if (v == 1)
        goto A;
    if (v == 0)
        goto C;
    if (v != 2)
        goto C;
    func_0C6428(0);
    return;
A:
    func_0C6428(0);
    func_018B98(4, 0);
    if (D_001B311C != 0)
        func_1258E0();
    else
        func_1258E8();
    return;
B:
    func_0C6428(0);
    return;
C:
    func_0C6680(1);
    return;
}
