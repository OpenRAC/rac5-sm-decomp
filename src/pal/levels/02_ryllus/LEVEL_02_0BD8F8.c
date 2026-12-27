/* RAC5 role
 * Symbol: func_0BD8F8
 * Name: RequestCounterDisplay
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Requests state 2 for the counter unless the slot is locked. Converts the
 *   duration to whole ticks at 25 Hz.
 * Evidence: func_0BDEF8 draws this slot. The argument 75 from func_0BDE10 gives 31
 *   ticks after truncation.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0BE5B0
 */
typedef struct {
    char pad_00[0x08];
    int i_08;
    char pad_0C[0x04];
    int i_10;
    char pad_14[0x0C];
    int i_20;
    char pad_24[0x14];
} Rec;

extern Rec D_00211878[];

void func_0BD8F8(int index, int value) {
    if (D_00211878[index].i_10 != 0)
        return;
    D_00211878[index].i_08 = 2;
    D_00211878[index].i_20 = (int)((float)value * 0.016667f * 25.0f);
}
