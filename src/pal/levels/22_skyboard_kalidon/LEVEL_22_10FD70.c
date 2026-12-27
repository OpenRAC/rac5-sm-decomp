/* RAC5 role
 * Symbol: func_10FD70
 * Name: ActivateRaceCameraTweaker
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Resolves two groups of four camera offsets, leaving null entries alone.
 *   Scales the parameter at index 13 by 1.2 and enters state 1.
 * Evidence: AirRaceCameraTweaker.activate adds D_00165D74 to each nonzero entry. The
 *   scaled float's units are unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x110FC8
 */
extern int D_00165D74;

int func_10FD70(char *object)
{
    int *block;
    int *p;
    unsigned int i;

    block = *(int **)(object + 0x54);
    p = block;
    for (i = 0; i < 4; i++) {
        if (p[0] != 0) {
            p[0] = D_00165D74 + p[0];
        }
        if (p[4] != 0) {
            p[4] = D_00165D74 + p[4];
        }
        p++;
    }
    *(unsigned char *)(object + 0x45) = 1;
    *(float *)(block + 0xD) = *(float *)(block + 0xD) * 0.5f * 60.0f * (1.0f / 25.0f);
    return 1;
}
