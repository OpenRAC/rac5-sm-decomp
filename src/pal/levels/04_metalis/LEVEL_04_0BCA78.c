/* RAC5 role
 * Symbol: func_0BCA78
 * Name: RequestCounterDisplay
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Requests state 2 for the counter unless the slot is locked. Converts the
 *   duration to whole ticks at 25 Hz.
 * Evidence: func_0BCDF0 draws this slot. The argument 75 from func_0BCD08 gives 31
 *   ticks after truncation.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0BD730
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

extern Rec D_00215DE8[];

void func_0BCA78(int index, int value) {
    if (D_00215DE8[index].i_10 != 0)
        return;
    D_00215DE8[index].i_08 = 2;
    D_00215DE8[index].i_20 = (int)((float)value * 0.016667f * 25.0f);
}
