/* RAC5 role
 * Symbol: func_1D7698
 * Name: PlaceContactMark
 * Kind: descriptive
 * Subsystem: Effects / Contact marks
 * Confidence: medium
 * Behavior: Places one kind of contact mark at an object. It passes the
 *   object, the contact and the turn flag to func_1D1690 together with the
 *   effect group and the two parameter blocks of this kind. The float argument
 *   is not read.
 * Evidence: func_1D1690 builds the position and the axes of a mark from the
 *   object and the contact and hands them to the effect group in D_002092A0.
 *   LEVEL_01:0x19DC38, the foot and hand marks of the player, calls four such
 *   functions with the size 1.0 and picks one by a value of the player state.
 *   What the four kinds show is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1D7698; 39 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1D7698 */
extern void *D_002092A0;
extern unsigned char D_00209318[];
extern unsigned char D_00209338[];
extern void func_1D1690(void *, void *, void *, void *, void *, void *);

void func_1D7698(void *first, void *second, void *third, float scale)
{
    func_1D1690(D_002092A0, first, second,
                D_00209318, D_00209338, third);
}
