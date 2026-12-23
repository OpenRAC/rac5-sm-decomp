/* RAC5 role
 * Symbol: func_1C6A90
 * Name: PlaceContactMark
 * Kind: descriptive
 * Subsystem: Effects / Contact marks
 * Confidence: medium
 * Behavior: Places one kind of contact mark at an object. It passes the
 *   object, the contact and the turn flag to func_1C0A88 together with the
 *   effect group and the two parameter blocks of this kind. The float argument
 *   is not read.
 * Evidence: func_1C0A88 builds the position and the axes of a mark from the
 *   object and the contact and hands them to the effect group in D_001F8218.
 *   LEVEL_01:0x19DC38, the foot and hand marks of the player, calls four such
 *   functions with the size 1.0 and picks one by a value of the player state.
 *   What the four kinds show is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1C6A90; 39 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1C6A90 */
extern void *D_001F8218;
extern unsigned char D_001F8290[];
extern unsigned char D_001F82B0[];
extern void func_1C0A88(void *, void *, void *, void *, void *, void *);

void func_1C6A90(void *first, void *second, void *third, float scale)
{
    func_1C0A88(D_001F8218, first, second,
                D_001F8290, D_001F82B0, third);
}
