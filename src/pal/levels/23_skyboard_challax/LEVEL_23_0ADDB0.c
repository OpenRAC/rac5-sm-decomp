/* RAC5 role
 * Symbol: func_0ADDB0
 * Name: RequestCounterDisplay
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Requests state 2 for the counter unless the slot is locked. Converts the
 *   duration to whole ticks at 25 Hz.
 * Evidence: func_0AE3B0 draws this slot. The argument 75 from func_0AE2C8 gives 31
 *   ticks after truncation.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0AE9F8
 */
typedef struct {
    char pad_00[0x08];
    int i_08;
    char pad_0C[4];
    int i_10;
    char pad_14[0x0C];
    int i_20;
    char pad_24[0x14];
} Rec;

extern Rec D_001CFCB8[];

void func_0ADDB0(int a0, int a1) {
    if (D_001CFCB8[a0].i_10 != 0)
        return;
    D_001CFCB8[a0].i_08 = 2;
    D_001CFCB8[a0].i_20 = (int)((float)a1 * 0.016667f * 25.0f);
}
