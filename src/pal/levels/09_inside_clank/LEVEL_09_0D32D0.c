/* RAC5 role
 * Symbol: func_0D32D0
 * Name: ResolvePauseChoice
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Closes the dialog on either answer and requests state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001EF06C selects func_12EE08 or func_12EE10 after acceptance. Both
 *   resolve to empty functions in the corresponding USA module.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0D4130
 */
extern long func_0D3D08(void);
extern void func_0D3FE0(int a);
extern void func_019C18(int a, int b);
extern unsigned char D_001EF06C;
extern void func_12EE08(void);
extern void func_12EE10(void);
extern void func_0D4238(int a);

void func_0D32D0(int arg) {
    long v = func_0D3D08();

    if (v == 1)
        goto A;
    if (v == 0)
        goto C;
    if (v != 2)
        goto C;
    func_0D3FE0(0);
    return;
A:
    func_0D3FE0(0);
    func_019C18(4, 0);
    if (D_001EF06C != 0)
        func_12EE08();
    else
        func_12EE10();
    return;
B:
    func_0D3FE0(0);
    return;
C:
    func_0D4238(1);
    return;
}
