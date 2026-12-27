/* RAC5 role
 * Symbol: func_0D8080
 * Name: ResolvePauseChoice
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Closes the dialog on either answer and requests state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_0021956C selects func_138E70 or func_138E78 after acceptance. Both
 *   resolve to empty functions in the corresponding USA module.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0D8EE0
 */
extern long func_0D8AB8(void);
extern void func_0D8D90(int a);
extern void func_01AEE8(int a, int b);
extern unsigned char D_0021956C;
extern void func_138E70(void);
extern void func_138E78(void);
extern void func_0D8FE8(int a);

void func_0D8080(int arg) {
    long v = func_0D8AB8();

    if (v == 1)
        goto A;
    if (v == 0)
        goto C;
    if (v != 2)
        goto C;
    func_0D8D90(0);
    return;
A:
    func_0D8D90(0);
    func_01AEE8(4, 0);
    if (D_0021956C != 0)
        func_138E70();
    else
        func_138E78();
    return;
B:
    func_0D8D90(0);
    return;
C:
    func_0D8FE8(1);
    return;
}
