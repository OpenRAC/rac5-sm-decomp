/* RAC5 role
 * Symbol: func_0C4560
 * Name: ResolvePauseChoice
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Closes the dialog on either answer and requests state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001645EC selects func_10D358 or func_10D360 after acceptance. Both
 *   resolve to empty functions in the corresponding USA module.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0C5350
 */
extern long func_0C4F98(void);
extern void func_0C5270(int a);
extern void func_016E40(int a, int b);
extern unsigned char D_001645EC;
extern void func_10D358(void);
extern void func_10D360(void);
extern void func_0C54C8(int a);

void func_0C4560(int arg) {
    long v = func_0C4F98();

    if (v == 1)
        goto A;
    if (v == 0)
        goto C;
    if (v != 2)
        goto C;
    func_0C5270(0);
    return;
A:
    func_0C5270(0);
    func_016E40(4, 0);
    if (D_001645EC != 0)
        func_10D358();
    else
        func_10D360();
    return;
B:
    func_0C5270(0);
    return;
C:
    func_0C54C8(1);
    return;
}
