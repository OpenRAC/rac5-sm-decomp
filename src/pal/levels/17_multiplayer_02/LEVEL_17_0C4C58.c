/* RAC5 role
 * Symbol: func_0C4C58
 * Name: ResolvePauseChoice
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Closes the dialog on either answer and requests state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001A671C selects func_125318 or func_125320 after acceptance. Both
 *   resolve to empty functions in the corresponding USA module.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0C5A28
 */
extern long func_0C5690(void);
extern void func_0C5968(int a);
extern void func_018518(int a, int b);
extern unsigned char D_001A671C;
extern void func_125318(void);
extern void func_125320(void);
extern void func_0C5BC0(int a);

void func_0C4C58(int arg) {
    long v = func_0C5690();

    if (v == 1)
        goto A;
    if (v == 0)
        goto C;
    if (v != 2)
        goto C;
    func_0C5968(0);
    return;
A:
    func_0C5968(0);
    func_018518(4, 0);
    if (D_001A671C != 0)
        func_125318();
    else
        func_125320();
    return;
B:
    func_0C5968(0);
    return;
C:
    func_0C5BC0(1);
    return;
}
