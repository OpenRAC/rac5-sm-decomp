/* RAC5 role
 * Symbol: func_1E8D88
 * Name: PlaceContactMark
 * Kind: descriptive
 * Subsystem: Effects / Contact marks
 * Confidence: medium
 * Behavior: Places one kind of contact mark at an object. It passes the
 *   object, the contact and the turn flag to func_1E6328 together with the
 *   effect group and the two parameter blocks of this kind. The float argument
 *   is not read.
 * Evidence: func_1E6328 builds the position and the axes of a mark from the
 *   object and the contact and hands them to the effect group in D_0021E114.
 *   LEVEL_01:0x19DC38, the foot and hand marks of the player, calls four such
 *   functions with the size 1.0 and picks one by a value of the player state.
 *   What the four kinds show is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1E8D88; 39 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1E8D88 */
extern void *D_0021E114;
extern unsigned char D_0021E188[];
extern unsigned char D_0021E1A8[];
extern void func_1E6328(void *, void *, void *, void *, void *, void *);

void func_1E8D88(void *first, void *second, void *third, float scale)
{
    func_1E6328(D_0021E114, first, second,
                D_0021E188, D_0021E1A8, third);
}
