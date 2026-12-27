/* RAC5 role
 * Symbol: func_0191D8
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_018E58 tests the mode and
 *   func_018E18 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x019230
 */
void func_080958(void);
void func_099710(void);
int func_081228(int);
void func_0B5D78(int);
int func_018E58(int);
void func_018E18(int, int);
void func_001030(void);

void func_0191D8(void)
{
    func_080958();
    func_099710();
    if (func_081228(1) & 8) {
        func_0B5D78(4);
        if (func_018E58(10)) {
            func_018E18(4, 0);
            return;
        }
        if (func_018E58(4))
            func_018E18(10, 0);
    }
    func_001030();
}
