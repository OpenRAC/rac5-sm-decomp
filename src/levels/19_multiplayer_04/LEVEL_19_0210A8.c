/* RAC5 role
 * Symbol: func_0210A8
 * Name: RefreshHeldEquipmentStateBits
 * Kind: inferred
 * Subsystem: Multiplayer / Equipment menu
 * Confidence: medium
 * Behavior: Returns unless the current equipment kind of the record equals
 *   the wanted kind, the word at +0x9C4 is not 12 and the first held object
 *   exists. Then refreshes the state bits of that object, and of the second
 *   held object when there is one.
 * Evidence: func_020E28 writes the state bits of one equipment kind; the
 *   value -1 makes it look up the level itself. The held objects are the
 *   pointers at +0x5A4 and +0x5A8 and their bits start at +0x74. What the
 *   value 12 at +0x9C4 stands for is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0210A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0210A8 */
extern void func_020E28(void *, int, int, int);

void func_0210A8(char *record, int wanted)
{
    int state = *(int *)(record + 0x9a0);
    if (state == wanted && *(int *)(record + 0x9c4) != 12 &&
        *(int *)(record + 0x5a4) != 0) {
        func_020E28(*(char **)(record + 0x5a4) + 0x74,
                    state, *(int *)(record + 0xf8), -1);
        if (*(int *)(record + 0x5a8) != 0) {
            func_020E28(*(char **)(record + 0x5a8) + 0x74,
                        state, *(int *)(record + 0xf8), -1);
        }
    }
}
