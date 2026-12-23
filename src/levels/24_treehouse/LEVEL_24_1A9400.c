/* RAC5 role
 * Symbol: func_1A9400
 * Name: PlaceContactMark
 * Kind: descriptive
 * Subsystem: Effects / Contact marks
 * Confidence: medium
 * Behavior: Places one kind of contact mark at an object. It passes the
 *   object, the contact and the turn flag to func_1A1B90 together with the
 *   effect group and the two parameter blocks of this kind. The float argument
 *   is not read.
 * Evidence: func_1A1B90 builds the position and the axes of a mark from the
 *   object and the contact and hands them to the effect group in D_001DA108.
 *   LEVEL_01:0x19DC38, the foot and hand marks of the player, calls four such
 *   functions with the size 1.0 and picks one by a value of the player state.
 *   What the four kinds show is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1A9400; 39 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1A9400 */
extern void *D_001DA108;
extern unsigned char D_001DA180[];
extern unsigned char D_001DA1A0[];
extern void func_1A1B90(void *, void *, void *, void *, void *, void *);

void func_1A9400(void *first, void *second, void *third, float scale)
{
    func_1A1B90(D_001DA108, first, second,
                D_001DA180, D_001DA1A0, third);
}
