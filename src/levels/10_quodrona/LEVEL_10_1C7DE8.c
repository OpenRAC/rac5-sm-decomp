/* RAC5 role
 * Symbol: func_1C7DE8
 * Name: EnterStateFour
 * Kind: descriptive
 * Subsystem: Actors / State machine
 * Confidence: medium
 * Behavior: Puts the object in state 4 by calling func_1C7EC0 with that
 *   number. It returns nothing.
 * Evidence: func_1C7EC0 receives the object and the number 4 and does the
 *   change. What state 4 looks like in the game is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1C7DE8; one complete USA placement
 */

/* LEVEL_10.REL:0x1C7DE8 */
struct Moby;

extern void func_1C7EC0(struct Moby *moby, unsigned int state);

void func_1C7DE8(struct Moby *moby)
{
    func_1C7EC0(moby, 4);
}
