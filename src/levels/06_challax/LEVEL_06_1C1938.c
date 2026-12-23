/* RAC5 role
 * Symbol: func_1C1938
 * Name: PlaceContactMark
 * Kind: descriptive
 * Subsystem: Effects / Contact marks
 * Confidence: medium
 * Behavior: Places one kind of contact mark at an object. It passes the
 *   object, the contact and the turn flag to func_1BD670 together with the
 *   effect group and the two parameter blocks of this kind. The float argument
 *   is not read.
 * Evidence: func_1BD670 builds the position and the axes of a mark from the
 *   object and the contact and hands them to the effect group in D_001F807C.
 *   LEVEL_01:0x19DC38, the foot and hand marks of the player, calls four such
 *   functions with the size 1.0 and picks one by a value of the player state.
 *   What the four kinds show is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1C1938; 39 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1C1938 */
extern void *D_001F807C;
extern unsigned char D_001F80F0[];
extern unsigned char D_001F8110[];
extern void func_1BD670(void *, void *, void *, void *, void *, void *);

void func_1C1938(void *first, void *second, void *third, float scale)
{
    func_1BD670(D_001F807C, first, second,
                D_001F80F0, D_001F8110, third);
}
