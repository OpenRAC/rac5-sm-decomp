/* RAC5 role
 * Symbol: func_017200
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_016E80 tests the mode and
 *   func_016E40 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x017258
 */
void func_078AD0(void);
void func_08E510(void);
int func_0793A0(int);
void func_0AA960(int);
int func_016E80(int);
void func_016E40(int, int);
void func_000F98(void);

void func_017200(void)
{
    func_078AD0();
    func_08E510();
    if (func_0793A0(1) & 8) {
        func_0AA960(4);
        if (func_016E80(10)) {
            func_016E40(4, 0);
            return;
        }
        if (func_016E80(4))
            func_016E40(10, 0);
    }
    func_000F98();
}
