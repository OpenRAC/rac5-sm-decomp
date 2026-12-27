/* RAC5 role
 * Symbol: func_0196F8
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_019378 tests the mode and
 *   func_019338 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x019750
 */
void func_07D578(void);
void func_096BD8(void);
int func_07DE48(int);
void func_0B3250(int);
int func_019378(int);
void func_019338(int, int);
void func_001228(void);

void func_0196F8(void)
{
    func_07D578();
    func_096BD8();
    if (func_07DE48(1) & 8) {
        func_0B3250(4);
        if (func_019378(10)) {
            func_019338(4, 0);
            return;
        }
        if (func_019378(4))
            func_019338(10, 0);
    }
    func_001228();
}
