/* RAC5 role
 * Symbol: func_018938
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_018558 tests the mode and
 *   func_018518 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x018960
 */
void func_079670(void);
void func_08E640(void);
int func_079F40(int);
void func_0AAE00(int);
int func_018558(int);
void func_018518(int, int);
void func_000E20(void);

void func_018938(void)
{
    func_079670();
    func_08E640();
    if (func_079F40(1) & 8) {
        func_0AAE00(4);
        if (func_018558(10)) {
            func_018518(4, 0);
            return;
        }
        if (func_018558(4))
            func_018518(10, 0);
    }
    func_000E20();
}
