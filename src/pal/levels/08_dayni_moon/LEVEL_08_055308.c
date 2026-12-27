/* RAC5 role
 * Symbol: func_055308
 * Name: SelectActionFromFlags
 * Kind: descriptive
 * Subsystem: Player actions
 * Confidence: medium
 * Behavior: Starts state 4 or requests action 5 from the input flags. Returns
 *   one if either request was made.
 * Evidence: The test of settings offset 0x24 changes the mask. The action
 *   names are unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x055470
 */

extern char D_0023CB2C[];

int func_055308(char *o, int flags)
{
    int state;

    if (flags & 0x200) {
        *(short *)(o + 0x100) = 4;
        *(float *)(o + 0x140) = 12.500249f;
        *(int *)(o + 0x168) = 2;
        *(int *)(o + 0x134) = 0;
        return 1;
    }
    state = *(int *)(*(int *)D_0023CB2C + 0x24);
    if (state == 2 ? (flags & 0x4100) : (flags & 0x4000)) {
        *(int *)(o + 0xC0C) = 5;
        return 1;
    }
    return 0;
}
