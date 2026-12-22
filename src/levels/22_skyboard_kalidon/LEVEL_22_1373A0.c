/* RAC5 role
 * Symbol: func_1373A0
 * Name: RestartPathRider
 * Kind: descriptive
 * Subsystem: Actors / Path riders
 * Confidence: high
 * Behavior: Resets a path rider with func_136F60, then passes the object,
 *   its state byte at 0x45 and the value 1 to func_134D70, which changes the
 *   state. Returns nothing.
 * Evidence: func_136F60 restores the state record, saves the lowered
 *   position and places the object on the first path point. The state byte is
 *   the current state in the other calls of func_134D70. The name of state 1
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x1373A0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x1373A0 */
extern void func_136F60(char *record);
extern void func_134D70(char *, unsigned char, int);

void func_1373A0(char *record)
{
    func_136F60(record);
    func_134D70(record, record[0x45], 1);
}
