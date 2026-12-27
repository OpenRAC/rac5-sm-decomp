/* RAC5 role
 * Symbol: func_0004AB20
 * Name: RampExtraGravity
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: In air state 1, count down while the selected button mask is active. After
 *   the delay add 0.00288 to extra gravity up to 0.01008. Reset the delay to 10000 when
 *   the mask is clear.
 * Evidence: func_040780 adds this field to base gravity before calling func_048B98. The
 *   input layout selects mask 0x4100 for layout 2 and 0x4000 otherwise.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x049370
 */
extern int *DAT_001FCFAC;

void func_0004AB20(char *param_1)
{
    unsigned int *base = (unsigned int *)(param_1 + 0xC0);
    float value;

    if (*(int *)(param_1 + 0x168) != 1)
        return;
    if ((DAT_001FCFAC[9] == 2 && (base[5] & 0x4100) != 0) ||
        (DAT_001FCFAC[9] != 2 && (base[5] & 0x4000) != 0)) {
        float timer;

        value = *(float *)(param_1 + 0x13C);
        value -= 1.0f;
        *(float *)(param_1 + 0x13C) = value;
        if (value > 0.0f)
            return;
        timer = *(float *)(param_1 + 0x138) + 0.00288f;
        *(float *)(param_1 + 0x138) = timer;
        if (0.01008f < timer)
            *(float *)(param_1 + 0x138) = 0.01008f;
        return;
    }
    *(float *)(param_1 + 0x13C) = 10000.0f;
}
