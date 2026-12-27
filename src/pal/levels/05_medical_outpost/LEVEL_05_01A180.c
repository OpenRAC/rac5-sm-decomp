/* RAC5 role
 * Symbol: func_01A180
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_019E00 tests the mode and
 *   func_019DC0 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x01A1D8
 */
void func_085010(void);
void func_09E448(void);
int func_0858E0(int);
void func_0BAA60(int);
int func_019E00(int);
void func_019DC0(int, int);
void func_001228(void);

void func_01A180(void)
{
    func_085010();
    func_09E448();
    if (func_0858E0(1) & 8) {
        func_0BAA60(4);
        if (func_019E00(10)) {
            func_019DC0(4, 0);
            return;
        }
        if (func_019E00(4))
            func_019DC0(10, 0);
    }
    func_001228();
}
