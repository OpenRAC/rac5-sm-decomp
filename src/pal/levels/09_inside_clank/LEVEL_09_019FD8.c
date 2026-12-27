/* RAC5 role
 * Symbol: func_019FD8
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_019C58 tests the mode and
 *   func_019C18 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x01A030
 */
void func_084070(void);
void func_09D148(void);
int func_084940(int);
void func_0B9768(int);
int func_019C58(int);
void func_019C18(int, int);
void func_001228(void);

void func_019FD8(void)
{
    func_084070();
    func_09D148();
    if (func_084940(1) & 8) {
        func_0B9768(4);
        if (func_019C58(10)) {
            func_019C18(4, 0);
            return;
        }
        if (func_019C58(4))
            func_019C18(10, 0);
    }
    func_001228();
}
