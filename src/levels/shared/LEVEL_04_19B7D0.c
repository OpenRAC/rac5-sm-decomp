/* RAC5 role
 * Symbol: func_19B7D0
 * Name: IsStateZero
 * Kind: descriptive
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Returns 1 when the state byte of the object is 0 and 0
 *   otherwise. Nothing is changed.
 * Evidence: The word at 0x70 of the class records of Microbot and
 *   MicrobotTossBomb in the modules LEVEL_04 and LEVEL_08 holds the address of
 *   one place each; no direct call exists. The byte at 0x45 is the state that
 *   the neighbour LEVEL_04:0x198170 of the Microbot sets to 1. What the slot
 *   at 0x70 asks is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x197F70, LEVEL_04.REL + 0x19B7D0,
 *   LEVEL_08.REL + 0x1B8CA0 and 1 more placement of this source; 4 complete
 *   USA placements share this behavior
 */

/* LEVEL_04.REL:0x197F70 */
struct Obj {
    char pad00[0x45];
    unsigned char b45;
};

int func_19B7D0(struct Obj *o)
{
    return o->b45 == 0;
}
