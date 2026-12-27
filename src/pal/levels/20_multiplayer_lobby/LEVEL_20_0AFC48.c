/* RAC5 role
 * Symbol: func_0AFC48
 * Name: ResolvePauseChoice
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Closes the dialog on either answer and requests state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001157FC selects func_0F79A0 or func_0F79A8 after acceptance. Both
 *   resolve to empty functions in the corresponding USA module.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0B09A8
 */
extern long func_0B0680(void);
extern void func_0B0958(int a);
extern void func_016950(int a, int b);
extern unsigned char D_001157FC;
extern void func_0F79A0(void);
extern void func_0F79A8(void);
extern void func_0B0BB0(int a);

void func_0AFC48(int arg) {
    long v = func_0B0680();

    if (v == 1)
        goto A;
    if (v == 0)
        goto C;
    if (v != 2)
        goto C;
    func_0B0958(0);
    return;
A:
    func_0B0958(0);
    func_016950(4, 0);
    if (D_001157FC != 0)
        func_0F79A0();
    else
        func_0F79A8();
    return;
B:
    func_0B0958(0);
    return;
C:
    func_0B0BB0(1);
    return;
}
