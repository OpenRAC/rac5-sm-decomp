/* RAC5 role
 * Symbol: func_0193E8
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_019068 tests the mode and
 *   func_019028 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x019440
 */
void func_080530(void);
void func_09A668(void);
int func_080E00(int);
void func_0B6DB8(int);
int func_019068(int);
void func_019028(int, int);
void func_001228(void);

void func_0193E8(void)
{
    func_080530();
    func_09A668();
    if (func_080E00(1) & 8) {
        func_0B6DB8(4);
        if (func_019068(10)) {
            func_019028(4, 0);
            return;
        }
        if (func_019068(4))
            func_019028(10, 0);
    }
    func_001228();
}
