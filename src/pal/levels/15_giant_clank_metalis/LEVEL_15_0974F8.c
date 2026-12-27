/* RAC5 role
 * Symbol: func_0974F8
 * Name: RequestCounterDisplay
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Requests state 2 for the counter unless the slot is locked. Converts the
 *   duration to whole ticks at 25 Hz.
 * Evidence: func_097C88 draws this slot. The argument 75 from func_097BA0 gives 31
 *   ticks after truncation.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x098100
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

extern Rec D_00151538[];

void func_0974F8(int a0, int a1) {
    if (D_00151538[a0].i_10 != 0)
        return;
    D_00151538[a0].i_08 = 2;
    D_00151538[a0].i_20 = (int)((float)a1 * 0.016667f * 25.0f);
}
