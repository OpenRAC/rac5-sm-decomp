/* RAC5 role
 * Symbol: func_018600
 * Name: TogglePlayMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Update controllers and switch between modes 10 and 4 on button mask 8. Skip
 *   the final update when returning from 10 to 4.
 * Evidence: UpdateDisplayAndMode invokes this in mode 10. func_018220 tests the mode and
 *   func_0181E0 requests its replacement. The purpose of mode 10 is unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x018628
 */
void func_078578(void);
void func_08E160(void);
int func_078E48(int);
void func_0AA898(int);
int func_018220(int);
void func_0181E0(int, int);
void func_000E90(void);

void func_018600(void)
{
    func_078578();
    func_08E160();
    if (func_078E48(1) & 8) {
        func_0AA898(4);
        if (func_018220(10)) {
            func_0181E0(4, 0);
            return;
        }
        if (func_018220(4))
            func_0181E0(10, 0);
    }
    func_000E90();
}
