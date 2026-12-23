/* RAC5 role
 * Symbol: func_1A35D8
 * Name: PlaceContactMark
 * Kind: descriptive
 * Subsystem: Effects / Contact marks
 * Confidence: medium
 * Behavior: Places one kind of contact mark at an object. It passes the
 *   object, the contact and the turn flag to func_1A3028 together with the
 *   effect group and the two parameter blocks of this kind. The float argument
 *   is not read.
 * Evidence: func_1A3028 builds the position and the axes of a mark from the
 *   object and the contact and hands them to the effect group in D_001DC38C.
 *   LEVEL_01:0x19DC38, the foot and hand marks of the player, calls four such
 *   functions with the size 1.0 and picks one by a value of the player state.
 *   What the four kinds show is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1A35D8; 39 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1A35D8 */
extern void *D_001DC38C;
extern unsigned char D_001DC408[];
extern unsigned char D_001DC428[];
extern void func_1A3028(void *, void *, void *, void *, void *, void *);

void func_1A35D8(void *first, void *second, void *third, float scale)
{
    func_1A3028(D_001DC38C, first, second,
                D_001DC408, D_001DC428, third);
}
