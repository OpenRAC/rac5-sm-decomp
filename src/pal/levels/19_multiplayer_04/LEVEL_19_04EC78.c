/* RAC5 role
 * Symbol: func_04EC78
 * Name: StartHitPathResponse
 * Kind: descriptive
 * Subsystem: Multiplayer / Character damage
 * Confidence: medium
 * Behavior: Selects the indexed path or the default for a negative index. Unless the path
 *   is missing or the player is in state five, starts a response at 0.12 and sets a 50
 *   frame timer.
 * Evidence: HandleCharacterHit calls this routine. func_0506C8 locates the nearest point
 *   on the selected path.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x04EDA0
 */
extern void func_0506C8(char *, void *, float);

void func_04EC78(char *state)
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
    if (object == 0) {
        return;
    }
    if (*(unsigned short *)(state + 0x108) == 5) {
        return;
    }
    func_0506C8(state, object, 0.12f);
    *(float *)(state + 0xCD8) = 50.0f;
}
