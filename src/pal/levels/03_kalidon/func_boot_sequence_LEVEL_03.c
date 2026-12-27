/* RAC5 role
 * Symbol: func_01A950
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_01A868 tests the mode and
 *   func_01A828 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x01A9A8
 */
void func_087510(void);
void func_09FC18(void);
int func_087DE0(int);
void func_0BC2A0(int);
int func_01A5D0(int);
void func_01A590(int, int);
void func_001250(void);

void func_01A950(void)
{
    func_087510();
    func_09FC18();
    if (func_087DE0(1) & 8) {
        func_0BC2A0(4);
        if (func_01A5D0(10)) {
            func_01A590(4, 0);
            return;
        }
        if (func_01A5D0(4))
            func_01A590(10, 0);
    }
    func_001250();
}
