/* RAC5 role
 * Symbol: func_1D9B38
 * Name: PlaceContactMark
 * Kind: descriptive
 * Subsystem: Effects / Contact marks
 * Confidence: medium
 * Behavior: Places one kind of contact mark at an object. It passes the
 *   object, the contact and the turn flag to func_1D1690 together with the
 *   effect group and the two parameter blocks of this kind. The float argument
 *   is not read.
 * Evidence: func_1D1690 builds the position and the axes of a mark from the
 *   object and the contact and hands them to the effect group in D_00209644.
 *   LEVEL_01:0x19DC38, the foot and hand marks of the player, calls four such
 *   functions with the size 1.0 and picks one by a value of the player state.
 *   What the four kinds show is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1D9B38; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1D9B38 */
extern void *D_00209644;
extern unsigned char D_00209610[];
extern unsigned char D_00209630[];
extern void func_1D1690(void *, void *, void *, void *, void *, void *);

void func_1D9B38(void *first, void *second, void *third, float scale)
{
    func_1D1690(D_00209644, first, second, D_00209610, D_00209630, third);
}
