/* RAC5 role
 * Symbol: func_1D1C40
 * Name: PlaceContactMark
 * Kind: descriptive
 * Subsystem: Effects / Contact marks
 * Confidence: medium
 * Behavior: Places one kind of contact mark at an object. It passes the
 *   object, the contact and the turn flag to func_1E1E28 together with the
 *   effect group and the two parameter blocks of this kind. The float argument
 *   is not read.
 * Evidence: func_1E1E28 builds the position and the axes of a mark from the
 *   object and the contact and hands them to the effect group in D_0022250C.
 *   LEVEL_01:0x19DC38, the foot and hand marks of the player, calls four such
 *   functions with the size 1.0 and picks one by a value of the player state.
 *   What the four kinds show is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1EBB38; 13 complete USA placements
 *   share this behavior
 */

/* USA LEVEL_03.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_1D1C40.c
   (LEVEL_01.REL 0x1D1C40), placed at 0x1EBB38..+68. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* Candidate for LEVEL_01.REL:0x1D1C40.
 * Forwards three values with a module context and two local records.
 * The helper's ownership and argument types remain provisional.
 */
extern void *D_0022250C;
extern unsigned char D_002224D8[];
extern unsigned char D_002224F8[];
extern void func_1E1E28(void *, void *, void *, void *, void *, void *);

void func_1D1C40(void *first, void *second, void *third, float scale)
{
    func_1E1E28(D_0022250C, first, second,
                D_002224D8, D_002224F8, third);
}
