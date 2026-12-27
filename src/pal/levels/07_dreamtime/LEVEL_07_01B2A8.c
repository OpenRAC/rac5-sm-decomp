/* RAC5 role
 * Symbol: func_01B2A8
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_01AF28 tests the mode and
 *   func_01AEE8 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x01B300
 */
void func_089788(void);
void func_0A1E70(void);
int func_08A058(int);
void func_0BE518(int);
int func_01AF28(int);
void func_01AEE8(int, int);
void func_001228(void);

void func_01B2A8(void)
{
    func_089788();
    func_0A1E70();
    if (func_08A058(1) & 8) {
        func_0BE518(4);
        if (func_01AF28(10)) {
            func_01AEE8(4, 0);
            return;
        }
        if (func_01AF28(4))
            func_01AEE8(10, 0);
    }
    func_001228();
}
