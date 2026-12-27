/* RAC5 role
 * Symbol: func_01A268
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_019EE8 tests the mode and
 *   func_019EA8 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x01A2C0
 */
void func_087A20(void);
void func_0A0F70(void);
int func_0882F0(int);
void func_0BD800(int);
int func_019EE8(int);
void func_019EA8(int, int);
void func_000FB8(void);

void func_01A268(void)
{
    func_087A20();
    func_0A0F70();
    if (func_0882F0(1) & 8) {
        func_0BD800(4);
        if (func_019EE8(10)) {
            func_019EA8(4, 0);
            return;
        }
        if (func_019EE8(4))
            func_019EA8(10, 0);
    }
    func_000FB8();
}
