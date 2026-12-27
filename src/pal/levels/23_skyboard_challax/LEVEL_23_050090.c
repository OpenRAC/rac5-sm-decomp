/* RAC5 role
 * Symbol: func_050090
 * Name: StartRailHitReaction
 * Kind: descriptive
 * Subsystem: Player / Grind rails
 * Confidence: high
 * Behavior: Select the indexed grind path or the main path for a negative index. If it
 *   exists, start the hit response with 0.12 and set a 50-tick timer.
 * Evidence: PLAYER_Damage calls this in state 0x37. The path lookup matches
 *   UpdateGrindRail and func_051BD0 selects rail state 7.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0501B8
 */
extern void func_051BD0(float, char *, void *);

void func_050090(char *state)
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
        func_051BD0(0.12f, state, object);
        *(float *)(state + 0xCD8) = 50.0f;
    }
}
