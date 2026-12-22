/* RAC5 role
 * Symbol: func_01DF40
 * Name: RefreshHeldItemFlags
 * Kind: descriptive
 * Subsystem: Gadgets / Availability
 * Confidence: medium
 * Behavior: Refreshes the flags of the two item records of a player when the
 *   given gadget is the one in use and the player is not in state 12. Each
 *   record that exists is passed to func_01DCC0 with the gadget number, the
 *   item number at 0xF8 and a level of -1.
 * Evidence: func_01DCC0 rewrites the flag bits of an item record from the
 *   ammo and level state of a gadget. The callers run this function after they
 *   changed the state of that gadget, with the player record as first
 *   argument. The names of the player fields are inferred from their use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x01DF40, LEVEL_21.REL + 0x01DF40; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x01DF40 */
extern void func_01DCC0(void *, int, int, int);

void func_01DF40(char *record, int wanted)
{
    int state = *(int *)(record + 0x9a0);
    if (state == wanted && *(int *)(record + 0x9c4) != 12 &&
        *(int *)(record + 0x5a4) != 0) {
        func_01DCC0(*(char **)(record + 0x5a4) + 0x74,
                    state, *(int *)(record + 0xf8), -1);
        if (*(int *)(record + 0x5a8) != 0) {
            func_01DCC0(*(char **)(record + 0x5a8) + 0x74,
                        state, *(int *)(record + 0xf8), -1);
        }
    }
}
