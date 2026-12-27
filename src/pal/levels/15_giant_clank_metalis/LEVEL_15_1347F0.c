/* RAC5 role
 * Symbol: func_1347F0
 * Name: CheckAnimationEnd
 * Kind: inferred
 * Subsystem: Animation
 * Confidence: medium
 * Behavior: Reports completion if no sequence is selected or if the current time is
 *   within 1/25 second of the end or later.
 * Evidence: func_1345E8 supplies the index. func_134760 divides the duration by the
 *   selected rate in D_00171AF0. The time check also drives gunfire.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x135EE8
 */
extern int func_1345E8(void);
extern float func_1347B0(void);
extern float func_134760(int handle);

int func_1347F0(void)
{
    int handle;
    float a;
    float b;
    int r;

    handle = func_1345E8();
    if (handle == -1)
        return 1;
    a = func_1347B0();
    b = func_134760(handle);
    a = a + (1.0f / 25.0f);
    r = 1;
    if (b <= a) {
    } else {
        r = 0;
    }
    return r;
}
