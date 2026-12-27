/* RAC5 role
 * Symbol: func_01A868
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_01A868 tests the mode and
 *   func_01A828 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x01A8C0
 */
void func_08A950(void);
void func_0A50A8(void);
int func_08B220(int);
void func_0C1CC8(int);
int func_01A4E8(int);
void func_01A4A8(int, int);
void func_001030(void);

void func_01A868(void)
{
    func_08A950();
    func_0A50A8();
    if (func_08B220(1) & 8) {
        func_0C1CC8(4);
        if (func_01A4E8(10)) {
            func_01A4A8(4, 0);
            return;
        }
        if (func_01A4E8(4))
            func_01A4A8(10, 0);
    }
    func_001030();
}
