/* RAC5 role
 * Symbol: func_13E430
 * Name: PlaceContactMark
 * Kind: descriptive
 * Subsystem: Effects / Contact marks
 * Confidence: medium
 * Behavior: Places one kind of contact mark at an object. It passes the
 *   object, the contact and the turn flag to func_13CC80 together with the
 *   effect group and the two parameter blocks of this kind. The float argument
 *   is not read.
 * Evidence: func_13CC80 builds the position and the axes of a mark from the
 *   object and the contact and hands them to the effect group in D_00166BA0.
 *   LEVEL_01:0x19DC38, the foot and hand marks of the player, calls four such
 *   functions with the size 1.0 and picks one by a value of the player state.
 *   What the four kinds show is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x13E430; 39 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x13E430 */
extern void *D_00166BA0;
extern unsigned char D_00166C18[];
extern unsigned char D_00166C38[];
extern void func_13CC80(void *, void *, void *, void *, void *, void *);

void func_13E430(void *first, void *second, void *third, float scale)
{
    func_13CC80(D_00166BA0, first, second,
                D_00166C18, D_00166C38, third);
}
