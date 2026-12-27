/* RAC5 role
 * Symbol: func_047FF8
 * Name: StartRailHitReaction
 * Kind: descriptive
 * Subsystem: Player / Grind rails
 * Confidence: high
 * Behavior: Select the indexed grind path or the main path for a negative index. If it
 *   exists, start the hit response with 0.12 and set a 50-tick timer.
 * Evidence: PLAYER_Damage calls this in state 0x37. The path lookup matches
 *   UpdateGrindRail and func_049B38 selects rail state 7.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0480F0
 */
extern void func_049B38(float, char *, void *);

void func_047FF8(char *state)
{
    void *object;
    char *root = *(char **)(state + 0xCA4);
    int index;
    char *table;

    if (root == 0)
        object = 0;
    else {
        index = *(int *)(state + 0xCC8);
        if (index >= 0) {
            table = *(char **)(root + 0x54);
            object = *(void **)(table + (index << 2) + 0x18);
        } else {
            table = *(char **)(root + 0x54);
            object = *(void **)(table + 0x10);
        }
    }
    if (object != 0) {
        func_049B38(0.12f, state, object);
        *(float *)(state + 0xCD8) = 50.0f;
    }
}
