/* RAC5 role
 * Symbol: func_020AB0
 * Name: RefreshHeldEquipmentStateBits
 * Kind: inferred
 * Subsystem: Multiplayer / Equipment menu
 * Confidence: medium
 * Behavior: Returns unless the current equipment kind of the record equals
 *   the wanted kind, the word at +0x9C4 is not 12 and the first held object
 *   exists. Then refreshes the state bits of that object, and of the second
 *   held object when there is one.
 * Evidence: func_020830 writes the state bits of one equipment kind; the
 *   value -1 makes it look up the level itself. The held objects are the
 *   pointers at +0x5A4 and +0x5A8 and their bits start at +0x74. What the
 *   value 12 at +0x9C4 stands for is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x020AB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x020AB0 */
extern void func_020830(void *, int, int, int);

void func_020AB0(char *record, int wanted)
{
    int state = *(int *)(record + 0x9a0);
    if (state == wanted && *(int *)(record + 0x9c4) != 12 &&
        *(int *)(record + 0x5a4) != 0) {
        func_020830(*(char **)(record + 0x5a4) + 0x74,
                    state, *(int *)(record + 0xf8), -1);
        if (*(int *)(record + 0x5a8) != 0) {
            func_020830(*(char **)(record + 0x5a8) + 0x74,
                        state, *(int *)(record + 0xf8), -1);
        }
    }
}
