/* RAC5 role
 * Symbol: func_0DC9B0
 * Name: ResolvePauseChoice
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Closes the dialog on either answer and requests state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_0021A22C selects func_13C218 or func_13C220 after acceptance. Both
 *   resolve to empty functions in the corresponding USA module.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0DD810
 */
extern long func_0DD3E8(void);
extern void func_0DD6C0(int a);
extern void func_01B188(int a, int b);
extern unsigned char D_0021A22C;
extern void func_13C218(void);
extern void func_13C220(void);
extern void func_0DD918(int a);

void func_0DC9B0(int arg) {
    long v = func_0DD3E8();

    if (v == 1)
        goto A;
    if (v == 0)
        goto C;
    if (v != 2)
        goto C;
    func_0DD6C0(0);
    return;
A:
    func_0DD6C0(0);
    func_01B188(4, 0);
    if (D_0021A22C != 0)
        func_13C218();
    else
        func_13C220();
    return;
B:
    func_0DD6C0(0);
    return;
C:
    func_0DD918(1);
    return;
}
