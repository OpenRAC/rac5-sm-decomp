/* RAC5 role
 * Symbol: func_016D70
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_016990 tests the mode and
 *   func_016950 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x016D98
 */
void func_066868(void);
void func_079A50(void);
int func_067138(int);
void func_095DF0(int);
int func_016990(int);
void func_016950(int, int);
void func_000DE0(void);

void func_016D70(void)
{
    func_066868();
    func_079A50();
    if (func_067138(1) & 8) {
        func_095DF0(4);
        if (func_016990(10)) {
            func_016950(4, 0);
            return;
        }
        if (func_016990(4))
            func_016950(10, 0);
    }
    func_000DE0();
}
