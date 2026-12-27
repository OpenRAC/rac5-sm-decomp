/* RAC5 role
 * Symbol: func_01B548
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_01A868 tests the mode and
 *   func_01A828 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x01B5A0
 */
void func_08DFE8(void);
void func_0A6780(void);
int func_08E8B8(int);
void func_0C2DC8(int);
int func_01B1C8(int);
void func_01B188(int, int);
void func_001228(void);

void func_01B548(void)
{
    func_08DFE8();
    func_0A6780();
    if (func_08E8B8(1) & 8) {
        func_0C2DC8(4);
        if (func_01B1C8(10)) {
            func_01B188(4, 0);
            return;
        }
        if (func_01B1C8(4))
            func_01B188(10, 0);
    }
    func_001228();
}
