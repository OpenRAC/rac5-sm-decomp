/* RAC5 role
 * Symbol: func_01ABE8
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_01A868 tests the mode and
 *   func_01A828 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x01AC40
 */
void func_0876B8(void);
void func_09FE90(void);
int func_087F88(int);
void func_0BC4B8(int);
int func_01A868(int);
void func_01A828(int, int);
void func_001228(void);

void func_01ABE8(void)
{
    func_0876B8();
    func_09FE90();
    if (func_087F88(1) & 8) {
        func_0BC4B8(4);
        if (func_01A868(10)) {
            func_01A828(4, 0);
            return;
        }
        if (func_01A868(4))
            func_01A828(10, 0);
    }
    func_001228();
}
