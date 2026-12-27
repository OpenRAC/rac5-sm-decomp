/* RAC5 role
 * Symbol: func_177958
 * Name: UpdateScopeStage
 * Kind: inferred
 * Subsystem: Weapons
 * Confidence: medium
 * Behavior: Sets the zoom step in stages one and two. Stage two also clears a
 *   flag and a linked word and requests animation zero.
 * Evidence: The field at 0x264 and the call to func_0797A8 agree with
 *   func_17A120. The stage names are unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x178CE8
 */

extern void func_0797A8(void *, int, int, int, float, float);

void func_177958(char *state)
{
    int stage = (unsigned char)state[0x46];

    switch (stage) {
    case 0:
        return;
    case 1:
        *(float *)(*(char **)(state + 0x58) + 0x264) = -0.2f;
        return;
    case 2: {
        char *node = *(char **)(state + 0x58);
        char *object = *(char **)node;
        *(unsigned int *)(state + 0x64) &= ~0x40000U;
        *(int *)(object + 0xFEC) = 0;
        *(float *)(node + 0x264) = -0.2f;
        func_0797A8(state, 0, 0, 1, 0.1f, 0.0f);
        return;
    }
    default:
        return;
    }
}
