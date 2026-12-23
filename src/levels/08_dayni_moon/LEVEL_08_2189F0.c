/* RAC5 role
 * Symbol: func_2189F0
 * Name: PlaceContactMark
 * Kind: descriptive
 * Subsystem: Effects / Contact marks
 * Confidence: medium
 * Behavior: Places one kind of contact mark at an object. It passes the
 *   object, the contact and the turn flag to func_211180 together with the
 *   effect group and the two parameter blocks of this kind. The float argument
 *   is not read.
 * Evidence: func_211180 builds the position and the axes of a mark from the
 *   object and the contact and hands them to the effect group in D_00252D90.
 *   LEVEL_01:0x19DC38, the foot and hand marks of the player, calls four such
 *   functions with the size 1.0 and picks one by a value of the player state.
 *   What the four kinds show is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x2189F0; 39 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x2189F0 */
extern void *D_00252D90;
extern unsigned char D_00252E08[];
extern unsigned char D_00252E28[];
extern void func_211180(void *, void *, void *, void *, void *, void *);

void func_2189F0(void *first, void *second, void *third, float scale)
{
    func_211180(D_00252D90, first, second,
                D_00252E08, D_00252E28, third);
}
