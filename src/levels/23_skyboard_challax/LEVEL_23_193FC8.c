/* RAC5 role
 * Symbol: func_193FC8
 * Name: RestartPathRider
 * Kind: descriptive
 * Subsystem: Actors / Path riders
 * Confidence: high
 * Behavior: Resets a path rider with func_193B88, then passes the object,
 *   its state byte at 0x45 and the value 1 to func_191998, which changes the
 *   state. Returns nothing.
 * Evidence: func_193B88 restores the state record, saves the lowered
 *   position and places the object on the first path point. The state byte is
 *   the current state in the other calls of func_191998. The name of state 1
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x193FC8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x193FC8 */
extern void func_193B88(char *record);
extern void func_191998(char *, unsigned char, int);

void func_193FC8(char *record)
{
    func_193B88(record);
    func_191998(record, record[0x45], 1);
}
