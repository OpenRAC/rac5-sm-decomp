/* RAC5 role
 * Symbol: func_0C4FF0
 * Name: ResolvePauseChoice
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Closes the dialog on either answer and requests state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001B429C selects func_126240 or func_126248 after acceptance. Both
 *   resolve to empty functions in the corresponding USA module.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0C5DC0
 */
extern long func_0C5A28(void);
extern void func_0C5D00(int a);
extern void func_018898(int a, int b);
extern unsigned char D_001B429C;
extern void func_126240(void);
extern void func_126248(void);
extern void func_0C5F58(int a);

void func_0C4FF0(int arg) {
    long v = func_0C5A28();

    if (v == 1)
        goto A;
    if (v == 0)
        goto C;
    if (v != 2)
        goto C;
    func_0C5D00(0);
    return;
A:
    func_0C5D00(0);
    func_018898(4, 0);
    if (D_001B429C != 0)
        func_126240();
    else
        func_126248();
    return;
B:
    func_0C5D00(0);
    return;
C:
    func_0C5F58(1);
    return;
}
