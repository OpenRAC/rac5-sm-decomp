/* RAC5 role
 * Symbol: func_046660
 * Name: AdvanceHeldInputTimer
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: In state one, counts down while the input mask matches and then raises the
 *   value by 0.01152 per frame up to 0.04032. A failed mask test resets the delay to
 *   10000.
 * Evidence: UpdatePlayerState calls this check. Mode two accepts either bit in 0x4100 and
 *   other modes require 0x4000. The control mapping is uncertain.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x046758
 */
extern int *D_001A1AB4;

void func_046660(char *param_1)
{
    unsigned int *base = (unsigned int *)(param_1 + 0xC0);
    float value;

    if (*(int *)(param_1 + 0x168) != 1)
        return;
    if ((D_001A1AB4[9] == 2 && (base[5] & 0x4100) != 0) ||
        (D_001A1AB4[9] != 2 && (base[5] & 0x4000) != 0)) {
        float timer;

        value = *(float *)(param_1 + 0x13C);
        value -= 1.0f;
        *(float *)(param_1 + 0x13C) = value;
        if (value > 0.0f)
            return;
        timer = *(float *)(param_1 + 0x138) + 0.01152f;
        *(float *)(param_1 + 0x138) = timer;
        if (0.04032f < timer)
            *(float *)(param_1 + 0x138) = 0.04032f;
        return;
    }
    *(float *)(param_1 + 0x13C) = 10000.0f;
}
