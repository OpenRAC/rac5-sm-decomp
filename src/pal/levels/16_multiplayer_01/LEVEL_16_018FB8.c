/* RAC5 role
 * Symbol: func_018FB8
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_018BD8 tests the mode and
 *   func_018B98 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x018FE0
 */
void func_078BF8(void);
void func_08F148(void);
int func_0794C8(int);
void func_0AB8C0(int);
int func_018BD8(int);
void func_018B98(int, int);
void func_000E20(void);

void func_018FB8(void)
{
    func_078BF8();
    func_08F148();
    if (func_0794C8(1) & 8) {
        func_0AB8C0(4);
        if (func_018BD8(10)) {
            func_018B98(4, 0);
            return;
        }
        if (func_018BD8(4))
            func_018B98(10, 0);
    }
    func_000E20();
}
