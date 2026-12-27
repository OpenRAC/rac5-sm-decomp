/* RAC5 role
 * Symbol: func_018CB8
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_0188D8 tests the mode and
 *   func_018898 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x018CE0
 */
void func_0790E0(void);
void func_08E9E0(void);
int func_0799B0(int);
void func_0AB198(int);
int func_0188D8(int);
void func_018898(int, int);
void func_000E20(void);

void func_018CB8(void)
{
    func_0790E0();
    func_08E9E0();
    if (func_0799B0(1) & 8) {
        func_0AB198(4);
        if (func_0188D8(10)) {
            func_018898(4, 0);
            return;
        }
        if (func_0188D8(4))
            func_018898(10, 0);
    }
    func_000E20();
}
