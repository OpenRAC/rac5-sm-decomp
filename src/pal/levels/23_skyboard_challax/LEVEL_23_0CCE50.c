/* RAC5 role
 * Symbol: func_0CCE50
 * Name: ResolvePauseChoice
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Closes the dialog on either answer and requests state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001D866C selects func_127608 or func_127610 after acceptance. Both
 *   resolve to empty functions in the corresponding USA module.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0CDC40
 */
extern long func_0CD888(void);
extern void func_0CDB60(int a);
extern void func_019338(int a, int b);
extern unsigned char D_001D866C;
extern void func_127608(void);
extern void func_127610(void);
extern void func_0CDDB8(int a);

void func_0CCE50(int arg) {
    long v = func_0CD888();

    if (v == 1)
        goto A;
    if (v == 0)
        goto C;
    if (v != 2)
        goto C;
    func_0CDB60(0);
    return;
A:
    func_0CDB60(0);
    func_019338(4, 0);
    if (D_001D866C != 0)
        func_127608();
    else
        func_127610();
    return;
B:
    func_0CDB60(0);
    return;
C:
    func_0CDDB8(1);
    return;
}
