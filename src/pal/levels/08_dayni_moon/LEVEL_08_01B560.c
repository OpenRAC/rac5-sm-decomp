/* RAC5 role
 * Symbol: func_01B560
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_01B1E0 tests the mode and
 *   func_01B1A0 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x01B5B8
 */
void func_08F708(void);
void func_0AA790(void);
int func_08FFD8(int);
void func_0C73D8(int);
int func_01B1E0(int);
void func_01B1A0(int, int);
void func_001228(void);

void func_01B560(void)
{
    func_08F708();
    func_0AA790();
    if (func_08FFD8(1) & 8) {
        func_0C73D8(4);
        if (func_01B1E0(10)) {
            func_01B1A0(4, 0);
            return;
        }
        if (func_01B1E0(4))
            func_01B1A0(10, 0);
    }
    func_001228();
}
