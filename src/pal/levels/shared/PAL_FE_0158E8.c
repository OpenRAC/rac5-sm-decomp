/* RAC5 role
 * Symbol: func_PAL_FE_0158E8
 * Name: InitializeMenuVector
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Sets three words to zero and the last float to one when enabled for priority 65535.
 * Evidence: The startup wrapper supplies both arguments. The vector purpose is uncertain.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0158E8
 */

typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_PAL_FE_000EDF08;

void func_PAL_FE_0158E8(int a0, int a1)
{
    if (a1 == 0xFFFF && a0 != 0) {
        D_PAL_FE_000EDF08.f_00 = 0;
        D_PAL_FE_000EDF08.f_04 = 0;
        D_PAL_FE_000EDF08.f_08 = 0;
        D_PAL_FE_000EDF08.f_0C = 1.0f;
    }
}
