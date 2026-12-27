/* RAC5 role
 * Symbol: func_016DD0
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_016A50 tests the mode and
 *   func_016A10 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x016DF8
 */
void func_06BD98(void);
void func_0807D0(void);
int func_06C668(int);
void func_09CB00(int);
int func_016A50(int);
void func_016A10(int, int);
void func_000D10(void);

void func_016DD0(void)
{
    func_06BD98();
    func_0807D0();
    if (func_06C668(1) & 8) {
        func_09CB00(4);
        if (func_016A50(10)) {
            func_016A10(4, 0);
            return;
        }
        if (func_016A50(4))
            func_016A10(10, 0);
    }
    func_000D10();
}
